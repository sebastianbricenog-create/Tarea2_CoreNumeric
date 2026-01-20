#ifndef CORE_NUMERIC_H
#define CORE_NUMERIC_H

#include <vector>
#include <concepts>
#include <numeric>
#include <cmath>
#include <algorithm>
#include <iterator>

namespace core_numeric {

    template <typename T>
    concept Addable = requires(T a, T b) {
        { a + b } -> std::same_as<T>;
    };

    template <typename T>
    concept Divisible = requires(T a, size_t n) {
        { a / n } -> std::same_as<T>;
    };

    template <typename T>
    concept Comparable = requires(T a, T b) {
        { a > b } -> std::convertible_to<bool>;
    };

    template <typename T>
    concept Iterable = requires(T t) {
        { std::begin(t) } -> std::input_iterator;
        { std::end(t) } -> std::input_iterator;
    };

    template <Iterable T>
    auto sum(const T& container) {
        std::iter_value_t<T> total{};
        for (const auto& item : container) total = total + item;
        return total;
    }

    template <Iterable T>
    auto mean(const T& container) {
        std::iter_value_t<T> total{};
        size_t count = 0;
        for (const auto& item : container) {
            total = total + item;
            count++;
        }
        return (count > 0) ? (total / count) : total;
    }

    template <Iterable T>
    auto max(const T& container) {
        auto it = std::begin(container);
        auto m = *it;
        for (; it != std::end(container); ++it) {
            if (*it > m) m = *it;
        }
        return m;
    }

    template <Iterable T>
    auto variance(const T& container) {
        auto m = mean(container);
        double var = 0;
        size_t count = 0;
        for (const auto& x : container) {
            double diff = static_cast<double>(x) - static_cast<double>(m);
            var += diff * diff;
            count++;
        }
        return (count > 0) ? (var / count) : 0.0;
    }

    template <Iterable T, typename UnaryOp>
    auto transform_reduce(const T& container, UnaryOp op) {
        using result_type = std::invoke_result_t<UnaryOp, std::iter_value_t<T>>;
        result_type total{};
        for (const auto& item : container) total = total + op(item);
        return total;
    }

    template <typename... Args>
    auto sum_variadic(Args... args) {
        return (args + ...);
    }

    template <typename... Args>
    auto mean_variadic(Args... args) {
        static_assert(sizeof...(args) > 0);
        return (args + ...) / sizeof...(args);
    }

    template <typename... Args>
    auto max_variadic(Args... args) {
        auto m = (args, ...);
        ((m = (args > m ? args : m)), ...);
        return m;
    }

    template <typename... Args>
    auto variance_variadic(Args... args) {
        if constexpr (sizeof...(args) > 1) {
            auto m = mean_variadic(args...);
            return ((std::pow(static_cast<double>(args) - static_cast<double>(m), 2) + ...) / sizeof...(args));
        } else {
            return 0.0;
        }
    }
}

#endif