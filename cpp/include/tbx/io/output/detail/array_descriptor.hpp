#pragma once

#include <concepts>

#include <tbx/io/output/field_view.hpp>
#include <tbx/io/output/detail/grid_3d.hpp>


namespace tbx::io::detail {

    template <std::floating_point Scalar>
    struct ArrayDescriptor {
        const FieldView<Scalar>* field;
        std::size_t num_components_out; // 3 for a Vector, regardless of D
        std::size_t bytes;
        std::size_t offset;

        explicit ArrayDescriptor(const FieldView<Scalar>& field) {}
    };

} // namespace tbx::io::detail