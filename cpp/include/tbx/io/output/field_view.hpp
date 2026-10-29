#pragma once

#include <array>
#include <cstddef>
#include <string>
#include <vector>

#include <tbx/concepts/arithmetic.hpp>

namespace tbx::io {

    enum class FieldKind { Scalar, Vector };

    template <concepts::Arithmetic Scalar>
    struct FieldView {
        std::string   name;
        FieldKind     kind;
        std::size_t   num_components;
        const Scalar* data;
    };


    template <concepts::Arithmetic Scalar>
    [[nodiscard]] FieldView<Scalar> makeScalarField(
        std::string name,
        const std::vector<Scalar>& buffer
    ) noexcept {
        return FieldView<Scalar>{
            .name           = std::move(name),
            .kind           = FieldKind::Scalar,
            .num_components = 1,
            .data           = buffer.data()
        };
    }

    template <concepts::Arithmetic Scalar, std::size_t D>
    [[nodiscard]] FieldView<Scalar> makeVectorField(
        std::string name,
        const std::vector<std::array<Scalar, D>>& buffer
    ) noexcept {
        return FieldView<Scalar>{
            .name           = std::move(name),
            .kind           = FieldKind::Vector,
            .num_components = D,
            .data           = reinterpret_cast<const Scalar*>(buffer.data())
        };
    }

} // namespace tbx::io