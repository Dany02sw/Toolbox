#pragma once

#include <cstddef>
#include <iostream>
#include <type_traits>

namespace toolbox::io {

    namespace detail {

        template <typename T, typename = void>
        struct is_streamable : std::false_type {};

        template <typename T>
        struct is_streamable<T, std::void_t<decltype(std::declval<std::ostream&>() << std::declval<T>())>>
            : std::true_type {};

    } // namespace detail

    /**
    * Print any number of arguments to stdout, space-separated, with a
    * trailing newline. Every argument type must support
    * operator<<(std::ostream&, T) — if one doesn't, this fails to compile
    * with a static_assert naming the exact requirement, instead of a page
    * of template-instantiation noise from inside <iostream>.
    *
    * Intended for occasional/diagnostic prints. For anything called every
    * timestep, prefer buffering and flushing every N steps instead.
    */
    template <typename... Args>
    void print(Args&&... args) {
        static_assert(
            (detail::is_streamable<Args>::value && ...),
            "toolbox::print: every argument must support operator<<(std::ostream&, T)"
        );
        std::size_t i = 0;
        ((std::cout << args << (++i < sizeof...(Args) ? " " : "")), ...);
        std::cout << "\n";
    }

} // namespace toolbox::io