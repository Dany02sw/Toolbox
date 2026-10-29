#pragma once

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

    template <std::size_t D, typename Scalar = double>
    class PVDWriter {
    public:
        PVDWriter(std::filesystem::path      directory,
                  std::string                 case_name,
                  std::array<std::size_t, D>  points,
                  std::array<Scalar, D>       spacing,
                  std::array<Scalar, D>       origin = {},
                  int                         filename_padding = 6)
            : directory_(std::move(directory))
            , case_name_(std::move(case_name))
            , padding_(filename_padding)
            , writer_(points, spacing, origin)
        {}

        void write_frame(std::size_t step, Scalar time, const std::vector<FieldView<Scalar>>& fields) {
            const std::string filename = frame_filename(step);
            writer_.write(directory_ / filename, fields);
            entries_.emplace_back(time, filename);
            write_pvd();
        }

    private:
        std::filesystem::path                        directory_;
        std::string                                  case_name_;
        int                                           padding_;
        VTKWriter<D, Scalar>                          writer_;
        std::vector<std::pair<Scalar, std::string>>   entries_;

        std::string frame_filename(std::size_t step) const {
            std::ostringstream oss;
            oss << case_name_ << "_" << std::setw(padding_) << std::setfill('0') << step << ".vti";
            return oss.str();
        }

        // Rewritten in full on every call: the file stays valid even if the run stops mid-simulation,
        // and the cost is negligible compared to the simulation itself (entries_ is tiny).
        void write_pvd() const {
            std::ofstream out(directory_ / (case_name_ + ".pvd"), std::ios::trunc);
            if (!out) throw std::runtime_error("PVDWriter: cannot open .pvd in " + directory_.string());
            out.precision(12);

            out << "<?xml version=\"1.0\"?>\n"
                << "<VTKFile type=\"Collection\" version=\"0.1\" byte_order=\"LittleEndian\">\n"
                << "  <Collection>\n";
            for (auto& [time, filename] : entries_) {
                out << "    <DataSet timestep=\"" << time << "\" part=\"0\" file=\"" << filename << "\"/>\n";
            }
            out << "  </Collection>\n"
                << "</VTKFile>\n";
        }
    };

} // namespace tbx::io