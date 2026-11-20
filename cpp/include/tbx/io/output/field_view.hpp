#pragma once

#include <algorithm>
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
        std::size_t   num_points;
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
            .num_points     = buffer.size(),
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
            .num_points     = buffer.size(),
            .data           = reinterpret_cast<const Scalar*>(buffer.data())
        };
    }


    // Explicit, caller-driven precision downcast (e.g. simulation data in double, output in float
    // to roughly halve file size). scratch is owned by the caller and meant to be reused across
    // frames of the same field, so a time series pays one allocation total, not one per frame.
    template <concepts::Arithmetic Target, concepts::Arithmetic Source>
    [[nodiscard]] FieldView<Target> castField(const FieldView<Source>& source, std::vector<Target>& scratch) {
        scratch.resize(source.num_points * source.num_components);
        std::copy_n(source.data, scratch.size(), scratch.begin());
        return FieldView<Target>{
            .name           = source.name,
            .kind           = source.kind,
            .num_components = source.num_components,
            .num_points     = source.num_points,
            .data           = scratch.data()
        };
    }

} // namespace tbx::io