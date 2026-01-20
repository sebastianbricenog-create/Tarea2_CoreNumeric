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
        { a + b } -> std::convertible_to<T>;
    };

    template <typename T>
    concept Iterable = requires(T t) {
        { std::begin(t) } -> std::input_iterator;
        { std::end(t) } -> std::input_iterator;
    };

    template <Iterable T>
    auto sum(const T& container) {
        using value_type = std::iter_value_t<T>;
        value_type total = {};
        for (const auto& item : container) total = total + item;
        return total;
    }

    template <Iterable T>
    auto mean(const T& container) {
        using value_type = std::iter_value_t<T>;
        value_type total = {};
        size_t count = 0;
        for (const auto& item : container) {
            total = total + item;
            count++;
        }
        return total / count;
    }

    template <typename... Args>
    auto max_variadic(Args... args) {
        return std::max({args...});
    }

    template <typename... Args>
    auto variance_variadic(Args... args) {
        std::vector<double> v = { static_cast<double>(args)... };
        double m = 0;
        for(auto x : v) m += x;
        m /= v.size();
        double var = 0;
        for(auto x : v) var += (x - m) * (x - m);
        return var / v.size();
    }

    template <Iterable T, typename UnaryOp>
    requires Addable<std::invoke_result_t<UnaryOp, std::iter_value_t<T>>>
    auto transform_reduce(const T& container, UnaryOp op) {
        using result_type = std::invoke_result_t<UnaryOp, std::iter_value_t<T>>;
        result_type total = {};
        for (const auto& item : container) total = total + op(item);
        return total;
    }
}

#endif