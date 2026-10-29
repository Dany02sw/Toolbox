#pragma once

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
                grid_3d_{points, spacing, origin},
                total_grid_num_points_{linalg::reduction<linalg::ProductOp>(points)} {}

            void write(const std::filesystem::path& file, const std::vector<FieldView<Scalar>>& fields) const {
                struct ArrayDesc {
                    const FieldView<Scalar>* field;
                    std::size_t num_components_out; // 3 for a Vector, regardless of D
                    std::size_t bytes;
                    std::size_t offset;
                };

                std::vector<ArrayDesc> descs;
                descs.reserve(fields.size());
                std::size_t running_offset = 0;
                for (auto& f : fields) {
                    const std::size_t comps = (f.kind == FieldKind::Vector) ? 3 : f.num_components;
                    const std::size_t bytes = total_grid_num_points_ * comps * sizeof(Scalar);
                    descs.push_back({&f, comps, bytes, running_offset});
                    running_offset += sizeof(std::uint32_t) + bytes; // size prefix + payload
                }

                const FieldView<Scalar>* scalars_attr = nullptr;
                const FieldView<Scalar>* vectors_attr = nullptr;
                for (auto& f : fields) {
                    if (f.kind == FieldKind::Scalar && !scalars_attr) scalars_attr = &f;
                    if (f.kind == FieldKind::Vector && !vectors_attr) vectors_attr = &f;
                }

                std::ofstream out(file, std::ios::binary | std::ios::trunc);
                if (!out) throw std::runtime_error("VTKWriter: cannot open " + file.string());
                out.precision(12);

                out << "<?xml version=\"1.0\"?>\n"
                    << "<VTKFile type=\"ImageData\" version=\"1.0\" byte_order=\"LittleEndian\" header_type=\"UInt32\">\n"
                    << "  <ImageData WholeExtent=\"0 " << grid_3d_.extent[0] << " 0 " << grid_3d_.extent[1] << " 0 " << grid_3d_.extent[2] << "\""
                    << " Origin=\"" << grid_3d_.origin[0] << " " << grid_3d_.origin[1] << " " << grid_3d_.origin[2] << "\""
                    << " Spacing=\"" << grid_3d_.spacing[0] << " " << grid_3d_.spacing[1] << " " << grid_3d_.spacing[2] << "\">\n"
                    << "    <Piece Extent=\"0 " << grid_3d_.extent[0] << " 0 " << grid_3d_.extent[1] << " 0 " << grid_3d_.extent[2] << "\">\n"
                    << "      <PointData";
                if (scalars_attr) out << " Scalars=\"" << scalars_attr->name << "\"";
                if (vectors_attr) out << " Vectors=\"" << vectors_attr->name << "\"";
                out << ">\n";

                for (auto& d : descs) {
                    out << "        <DataArray type=\"" << VTKTypeName<Scalar>::value << "\""
                        << " Name=\"" << d.field->name << "\""
                        << " NumberOfComponents=\"" << d.num_components_out << "\""
                        << " format=\"appended\" offset=\"" << d.offset << "\"/>\n";
                }

                out << "      </PointData>\n"
                    << "    </Piece>\n"
                    << "  </ImageData>\n"
                    << "  <AppendedData encoding=\"raw\">\n_";

                for (auto& d : descs) {
                    const std::uint32_t nbytes = static_cast<std::uint32_t>(d.bytes);
                    out.write(reinterpret_cast<const char*>(&nbytes), sizeof(nbytes));

                    if (d.field->kind == FieldKind::Vector) {
                        if constexpr (D != 3) {
                            std::vector<Scalar> padded(total_grid_num_points_ * 3, Scalar{0});
                            for (std::size_t p = 0; p < total_grid_num_points_; ++p)
                                for (std::size_t c = 0; c < D; ++c)
                                    padded[p * 3 + c] = d.field->data[p * D + c];
                            out.write(reinterpret_cast<const char*>(padded.data()), d.bytes);
                        } else {
                            out.write(reinterpret_cast<const char*>(d.field->data), d.bytes);
                        }
                    } else {
                        out.write(reinterpret_cast<const char*>(d.field->data), d.bytes);
                    }
                }

                out << "\n  </AppendedData>\n"
                    << "</VTKFile>\n";
            }

        private:
            const detail::Grid3D<Scalar> grid_3d_;
            const std::size_t total_grid_num_points_;

    };

} // namespace tbx::io