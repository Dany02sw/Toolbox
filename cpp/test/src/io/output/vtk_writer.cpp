// Writes a single .vti with three axis-aligned 0/1 stripe patterns plus a vector field built
// from them. The grid is deliberately non-cubic (8x6x4): if axes ever got swapped while writing,
// the box shape and the stripe orientation in ParaView would immediately look wrong.
#include <array>
#include <cstddef>
#include <vector>

#include <tbx/io/output/field_view.hpp>
#include <tbx/io/output/vtk_writer.hpp>

int main() {
    constexpr std::size_t nx = 8, ny = 6, nz = 4;
    const std::array<std::size_t, 3> points  = {nx, ny, nz};
    const std::array<double, 3>      spacing = {1.0, 1.0, 1.0};
    const std::array<double, 3>      origin  = {0.0, 0.0, 0.0};

    std::vector<double> stripe_x(nx * ny * nz);
    std::vector<double> stripe_y(nx * ny * nz);
    std::vector<double> stripe_z(nx * ny * nz);
    std::vector<std::array<double, 3>> stripe_vec(nx * ny * nz);

    // x varies fastest here, matching VTKWriter's convention that points[0] is the fastest-varying axis.
    std::size_t idx = 0;
    for (std::size_t z = 0; z < nz; ++z)
        for (std::size_t y = 0; y < ny; ++y)
            for (std::size_t x = 0; x < nx; ++x, ++idx) {
                stripe_x[idx]   = double(x % 2);
                stripe_y[idx]   = double(y % 2);
                stripe_z[idx]   = double(z % 2);
                stripe_vec[idx] = {stripe_x[idx], stripe_y[idx], stripe_z[idx]};
            }

    const std::vector<tbx::io::FieldView<double>> fields = {
        tbx::io::makeScalarField("stripe_x", stripe_x),
        tbx::io::makeScalarField("stripe_y", stripe_y),
        tbx::io::makeScalarField("stripe_z", stripe_z),
        tbx::io::makeVectorField<double, 3>("stripe_vec", stripe_vec)
    };

    tbx::io::VTKWriter<3, double> writer{points, spacing, origin};
    writer.write("stationary_pattern.vti", fields);

    return 0;
}