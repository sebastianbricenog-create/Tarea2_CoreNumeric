#ifndef CORE_NUMERIC_H
#define CORE_NUMERIC_H

#include <iostream>
#include <vector>
#include <concepts>
#include <iterator>
#include <type_traits>

namespace core_numeric {

    template <typename C>
    concept Iterable = requires (C c) {
        std::begin(c);
        std::end(c);
    };

    template <typename T>
    concept Addable = requires (T a, T b) {
        { a + b } -> std::same_as<T>;
    };

    template <typename T>
    concept Divisible = requires (T a, std::size_t n) {
        { a / n } -> std::same_as<T>;
    };

    template <typename T>
    concept Comparable = requires (T a, T b) {
        { a > b } -> std::convertible_to<bool>;
    };

    template <Iterable C>
    requires Addable<typename C::value_type>
    auto sum(const C& c) {
        typename C::value_type r{};
        for (const auto& x : c) r = r + x;
        return r;
    }

    template <Iterable C>
    requires Addable<typename C::value_type> && Divisible<typename C::value_type>
    auto mean(const C& c) {
        return sum(c) / c.size();
    }

    template <Iterable C, typename F>
    auto transform_reduce(const C& c, F f) {
        typename C::value_type r{};
        for (const auto& x : c) r = r + f(x);
        return r;
    }

    template <Iterable C>
    auto variance(const C& c) {
        auto m = mean(c);
        auto s = transform_reduce(c, [m](auto x) { return (x - m) * (x - m); });
        return s / c.size();
    }

    template <Iterable C>
    requires Comparable<typename C::value_type>
    auto max(const C& c) {
        auto m = *std::begin(c);
        for (const auto& x : c) if (x > m) m = x;
        return m;
    }

    template <Addable... Ts>
    auto sum_variadic(Ts... args) {
        return (args + ...);
    }

    template <typename... Ts>
    auto mean_variadic(Ts... args) {
        auto s = (args + ...);
        auto n = sizeof...(args);
        if constexpr (std::is_integral_v<decltype(s)>) {
            return s / n;
        } else {
            return s / static_cast<double>(n);
        }
    }

    template <Comparable T, Comparable... Ts>
    auto max_variadic(T f, Ts... r) {
        auto m = f;
        ((m = (r > m ? r : m)), ...);
        return m;
    }
}

#endif