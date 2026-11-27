#pragma once

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

#include <tbx/io/output/field_view.hpp>

namespace tbx::io::detail {

    template <typename Scalar>
    struct ArrayDescriptor {
        const FieldView<Scalar>* field;
        std::size_t num_components_out; // 3 for a Vector (padded if needed), field.num_components for a Scalar
        std::size_t bytes;
        std::size_t offset;
    };


    template <typename Scalar>
    [[nodiscard]] std::vector<ArrayDescriptor<Scalar>> computeArrayDescriptors(
        const std::vector<FieldView<Scalar>>& fields,
        std::size_t grid_num_points
    ) {
        std::vector<ArrayDescriptor<Scalar>> descriptors;
        descriptors.reserve(fields.size());

        std::size_t running_offset = 0;
        for (const FieldView<Scalar>& field : fields) {
            if (field.num_points != grid_num_points)
                throw std::runtime_error(
                    "VTKWriter: field '" + field.name + "' has " + std::to_string(field.num_points) +
                    " points, expected " + std::to_string(grid_num_points)
                );

            const std::size_t num_components_out = (field.kind == FieldKind::Vector) ? 3 : field.num_components;
            const std::size_t bytes = grid_num_points * num_components_out * sizeof(Scalar);
            descriptors.push_back({.field = &field, .num_components_out = num_components_out, .bytes = bytes, .offset = running_offset});
            running_offset += sizeof(std::uint32_t) + bytes; // size prefix + payload
        }
        return descriptors;
    }

    template <typename Scalar>
    [[nodiscard]] const FieldView<Scalar>* firstFieldOfKind(
        const std::vector<ArrayDescriptor<Scalar>>& descriptors,
        FieldKind kind
    ) noexcept {
        for (const ArrayDescriptor<Scalar>& desc : descriptors)
            if (desc.field->kind == kind)
                return desc.field;
        return nullptr;
    }

} // namespace tbx::io::detail