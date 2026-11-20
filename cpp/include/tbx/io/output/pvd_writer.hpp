#pragma once

#include <array>
#include <concepts>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include <tbx/io/output/vtk_writer.hpp>

namespace tbx::io {

    template <std::size_t D, std::floating_point Scalar = double>
    class PVDWriter {
        public:
            explicit PVDWriter(
                std::filesystem::path directory, std::string case_name,
                const std::array<std::size_t, D>& points,
                const std::array<Scalar, D>& spacing,
                const std::array<Scalar, D>& origin = {},
                int filename_padding = 6
            ) :
                directory_{std::move(directory)}, case_name_{std::move(case_name)},
                filename_padding_{filename_padding}, writer_{points, spacing, origin} {
                    std::filesystem::create_directories(directory_);
                }

            void writeFrame(std::size_t step, Scalar time, const std::vector<FieldView<Scalar>>& fields) {
                const std::string filename = frameFilename(step);
                writer_.write(directory_ / filename, fields);
                entries_.emplace_back(time, filename);
                writePVD();
            }

        private:
            std::filesystem::path directory_;
            std::string case_name_;
            int filename_padding_;
            VTKWriter<D, Scalar> writer_;
            std::vector<std::pair<Scalar, std::string>> entries_;

            [[nodiscard]] std::string frameFilename(std::size_t step) const {
                std::ostringstream oss;
                oss << case_name_ << "_" << std::setw(filename_padding_) << std::setfill('0') << step << ".vti";
                return oss.str();
            }

            // Rewritten in full on every frame: the collection stays valid even if the run stops
            // mid-simulation, and the cost is negligible since entries_ is tiny next to the simulation itself.
            void writePVD() const {
                std::ofstream out(directory_ / (case_name_ + ".pvd"), std::ios::trunc);
                if (!out) throw std::runtime_error("PVDWriter: cannot open .pvd in " + directory_.string());
                out.precision(12);

                out << "<?xml version=\"1.0\"?>\n"
                    << "<VTKFile type=\"Collection\" version=\"0.1\" byte_order=\"LittleEndian\">\n"
                    << "  <Collection>\n";
                for (const auto& [time, filename] : entries_)
                    out << "    <DataSet timestep=\"" << time << "\" part=\"0\" file=\"" << filename << "\"/>\n";
                out << "  </Collection>\n"
                    << "</VTKFile>\n";
            }
    };

} // namespace tbx::io