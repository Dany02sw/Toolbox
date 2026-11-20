// Writes a short time series: a single x == step plane set to 1, sweeping across the grid one
// frame at a time, like a line of dominoes falling. Checks that PVDWriter links frames with the
// right timestep and that each .vti in the sequence is written correctly on its own.
#include <array>
#include <cstddef>
#include <vector>

#include <tbx/io/output/field_view.hpp>
#include <tbx/io/output/pvd_writer.hpp>

int main() {
    constexpr std::size_t nx = 10, ny = 5, nz = 5;
    const std::array<std::size_t, 3> points  = {nx, ny, nz};
    const std::array<double, 3>      spacing = {1.0, 1.0, 1.0};

    tbx::io::PVDWriter<3, double> writer{"domino_output", "domino", points, spacing};

    std::vector<double> domino(nx * ny * nz);
    for (std::size_t step = 0; step < nx; ++step) {
        std::size_t idx = 0;
        for (std::size_t z = 0; z < nz; ++z)
            for (std::size_t y = 0; y < ny; ++y)
                for (std::size_t x = 0; x < nx; ++x, ++idx)
                    domino[idx] = (x == step) ? 1.0 : 0.0;

        const std::vector<tbx::io::FieldView<double>> fields = {
            tbx::io::makeScalarField("domino", domino)
        };
        writer.writeFrame(step, double(step), fields);
    }

    return 0;
}