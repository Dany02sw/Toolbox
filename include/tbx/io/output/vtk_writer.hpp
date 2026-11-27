#pragma once

#include <algorithm>
#include <array>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <vector>

#include <tbx/concepts/phys/dimension.hpp>
#include <tbx/io/output/field_view.hpp>
#include <tbx/io/output/detail/grid_3d.hpp>
#include <tbx/io/output/detail/array_descriptor.hpp>

namespace tbx::io {

    template <typename T> struct VTKTypeName;
    template <> struct VTKTypeName<float>  { static constexpr const char* value = "Float32"; };
    template <> struct VTKTypeName<double> { static constexpr const char* value = "Float64"; };


    template <std::size_t D, std::floating_point Scalar = double>
        requires concepts::phys::Dimension<D>
    class VTKWriter {
        public:
            explicit VTKWriter(
                const std::array<std::size_t, D>& points,
                const std::array<Scalar, D>&      spacing,
                const std::array<Scalar, D>&      origin = {}
            ) noexcept :
                grid_3d_{points, spacing, origin} {}

            void write(const std::filesystem::path& file, const std::vector<FieldView<Scalar>>& fields) const {
                const std::vector<detail::ArrayDescriptor<Scalar>> descriptors =
                    detail::computeArrayDescriptors(fields, grid_3d_.totNumPoints());

                std::ofstream out(file, std::ios::binary | std::ios::trunc);
                if (!out) throw std::runtime_error("VTKWriter: cannot open " + file.string());
                out.precision(12);

                writeHeader(out, descriptors);
                writeAppendedData(out, descriptors);
            }

        private:
            detail::Grid3D<Scalar>      grid_3d_;
            mutable std::vector<Scalar> pad_buffer_;

            void writeHeader(std::ofstream& out, const std::vector<detail::ArrayDescriptor<Scalar>>& descriptors) const {
                const FieldView<Scalar>* scalars_attr = detail::firstFieldOfKind(descriptors, FieldKind::Scalar);
                const FieldView<Scalar>* vectors_attr = detail::firstFieldOfKind(descriptors, FieldKind::Vector);

                out << "<?xml version=\"1.0\"?>\n"
                    << "<VTKFile type=\"ImageData\" version=\"1.0\" byte_order=\"LittleEndian\" header_type=\"UInt32\">\n"
                    << "  <ImageData WholeExtent=\"0 " << grid_3d_.extent(0) << " 0 " << grid_3d_.extent(1) << " 0 " << grid_3d_.extent(2) << "\""
                    << " Origin=\""  << grid_3d_.origin(0)  << " " << grid_3d_.origin(1)  << " " << grid_3d_.origin(2)  << "\""
                    << " Spacing=\"" << grid_3d_.spacing(0) << " " << grid_3d_.spacing(1) << " " << grid_3d_.spacing(2) << "\">\n"
                    << "    <Piece Extent=\"0 " << grid_3d_.extent(0) << " 0 " << grid_3d_.extent(1) << " 0 " << grid_3d_.extent(2) << "\">\n"
                    << "      <PointData";
                if (scalars_attr) out << " Scalars=\"" << scalars_attr->name << "\"";
                if (vectors_attr) out << " Vectors=\"" << vectors_attr->name << "\"";
                out << ">\n";

                for (const detail::ArrayDescriptor<Scalar>& desc : descriptors)
                    out << "        <DataArray type=\"" << VTKTypeName<Scalar>::value << "\""
                        << " Name=\"" << desc.field->name << "\""
                        << " NumberOfComponents=\"" << desc.num_components_out << "\""
                        << " format=\"appended\" offset=\"" << desc.offset << "\"/>\n";

                out << "      </PointData>\n"
                    << "    </Piece>\n"
                    << "  </ImageData>\n"
                    << "  <AppendedData encoding=\"raw\">\n_";
            }

            void writeAppendedData(std::ofstream& out, const std::vector<detail::ArrayDescriptor<Scalar>>& descriptors) const {
                for (const detail::ArrayDescriptor<Scalar>& desc : descriptors)
                    writeArray(out, desc);

                out << "\n  </AppendedData>\n"
                    << "</VTKFile>\n";
            }

            void writeArray(std::ofstream& out, const detail::ArrayDescriptor<Scalar>& desc) const {
                const std::uint32_t nbytes = static_cast<std::uint32_t>(desc.bytes);
                out.write(reinterpret_cast<const char*>(&nbytes), sizeof(nbytes));

                const FieldView<Scalar>& field = *desc.field;
                if (field.kind == FieldKind::Vector && field.num_components != desc.num_components_out)
                    out.write(reinterpret_cast<const char*>(computePaddedField(field).data()), desc.bytes);
                else
                    out.write(reinterpret_cast<const char*>(field.data), desc.bytes);
            }

            // Expands a Vector field with fewer than 3 physical components to 3, zero-filling the
            // rest (ParaView needs exactly 3 components to draw glyphs). pad_buffer_ is reused across
            // fields and frames, so this costs a fresh allocation only the first time it is needed.
            [[nodiscard]] const std::vector<Scalar>& computePaddedField(const FieldView<Scalar>& field) const {
                const std::size_t n_copy = std::min<std::size_t>(field.num_components, 3);
                pad_buffer_.assign(field.num_points * 3, Scalar{0});
                for (std::size_t p = 0; p < field.num_points; ++p)
                    std::copy_n(field.data + p * field.num_components, n_copy, pad_buffer_.begin() + p * 3);
                return pad_buffer_;
            }
    };

} // namespace tbx::io