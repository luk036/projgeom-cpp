// -*- coding: utf-16 -*-
#pragma once

/** @file fractions.hpp
 *  This is a C++ Library header.
 */

// #include <boost/operators.hpp>
// #include <cmath>
#include <array>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <type_traits>
#include <utility>

#include "common_concepts.h"

namespace fun {

    /**
     * @brief absolute
     *
     * @tparam T
     * @param[in] a
     * @return T
     */
    template <typename T> constexpr auto abs(const T& a) -> T {
        if constexpr (std::is_unsigned_v<T>) {
            return a;
        } else {
            return (a < T(0)) ? -a : a;
        }
    }

    /**
     * @brief Greatest common divider
     *
     * @tparam Mn
     * @param[in] _m
     * @param[in] _n
     * @return Mn
     */
    template <Integral Mn> constexpr auto gcd_recur(const Mn& _m, const Mn& _n) -> Mn {
        if (_n == 0) {
            return abs(_m);
        }
        return gcd_recur(_n, _m % _n);
    }

    /**
     * @brief Greatest common divisor
     *
     * @f[
     *     \gcd(m,n) = \begin{cases}
     *         |n| & \text{if } m = 0 \\
     *         \gcd(|m|, n \bmod |m|) & \text{otherwise}
     *     \end{cases}
     * @f]
     * @tparam Mn
     * @param[in] _m
     * @param[in] _n
     * @return Mn
     */
    template <Integral Mn> constexpr auto gcd(const Mn& _m, const Mn& _n) -> Mn {
        if (_m == 0) {
            return abs(_n);
        }
        return gcd_recur(_m, _n);
    }

    /**
     * @brief Least common multiple
     *
     * @f[
     *     \operatorname{lcm}(m,n) = \frac{|m|}{|m| \bmod |n|} \cdot |n|
     * @f]
     * @tparam Mn
     * @param[in] _m
     * @param[in] _n
     * @return Mn
     */
    template <Integral Mn> constexpr auto lcm(const Mn& _m, const Mn& _n) -> Mn {
        if (_m == 0 || _n == 0) {
            return 0;
        }
        return (abs(_m) / gcd(_m, _n)) * abs(_n);
    }

    /**
     * @brief Fraction
     *
     * @tparam Z
     */
    template <Integral Z> struct Fraction {
        Z _num;
        Z _den;

        /**
         * @brief Construct a new Fraction object from two values.
         *
         * @param[in] num numerator
         * @param[in] den denominator
         */
        constexpr Fraction(Z num, Z den) : _num{std::move(num)}, _den{std::move(den)} {
            this->normalize();
        }

        /**
         * @brief normalize to a canonical form
         *
         * denominator is always non-negative and co-prime with numerator
         */
        constexpr auto normalize() -> Z {
            this->normalize1();
            return this->normalize2();
        }

        /**
         * @brief normalize to a canonical form
         *
         * denominator is always non-negative
         */
        constexpr void normalize1() {
            if (this->_den < Z(0)) {
                this->_num = -this->_num;
                this->_den = -this->_den;
            }
        }

        /**
         * @brief normalize to a canonical form
         *
         * denominator is always co-prime with numerator
         */
        constexpr auto normalize2() -> Z {
            Z common = gcd(this->_num, this->_den);
            if (common == Z(1) || common == Z(0)) {
                return common;
            }
            this->_num /= common;
            this->_den /= common;
            return common;
        }

        /**
         * @brief Construct a new Fraction object from a single value (rvalue).
         */
        constexpr explicit Fraction(Z&& num) : _num{std::move(num)}, _den(Z(1)) {}

        /**
         * @brief Construct a new Fraction object from a single value (const ref).
         */
        constexpr explicit Fraction(const Z& num) : _num{num}, _den(1) {}

        /**
         * @brief Default construct a new Fraction object (0/1).
         */
        constexpr Fraction() : _num(0), _den(1) {}

        /**
         * @brief
         *
         * @return const Z&
         */
        [[nodiscard]] constexpr auto num() const noexcept -> const Z& { return _num; }

        /**
         * @brief
         *
         * @return const Z&
         */
        [[nodiscard]] constexpr auto den() const noexcept -> const Z& { return _den; }

        /**
         * @brief Cross product of two fractions
         *
         * @f[
         *     a/b \times c/d = ad - bc
         * @f]
         * @param[in] rhs
         * @return Z
         */
        constexpr auto cross(const Fraction& rhs) const -> Z {
            return this->_num * rhs._den - this->_den * rhs._num;
        }

        /** @name Comparison operators
         *  ==, !=, <, >, <=, >= etc.
         */
        ///@{

        /**
         * @brief Equal to
         *
         * @param[in] lhs
         * @param[in] rhs
         * @return true
         * @return false
         */
        friend constexpr auto operator==(Fraction lhs, Z rhs) -> bool {
            if (lhs._den == Z(1) || rhs == Z(0)) {
                return lhs._num == rhs;
            }
            std::swap(lhs._den, rhs);
            lhs.normalize2();
            return lhs._num == lhs._den * rhs;
        }

        /**
         * @brief Less than
         *
         * @param[in] lhs
         * @param[in] rhs
         * @return true
         * @return false
         */
        friend constexpr auto operator<(Fraction lhs, Z rhs) -> bool {
            if (lhs._den == Z(1) || rhs == Z(0)) {
                return lhs._num < rhs;
            }
            std::swap(lhs._den, rhs._num);
            lhs.normalize2();
            return lhs._num < lhs._den * rhs;
        }

        /**
         * @brief Less than
         *
         * @param[in] lhs
         * @param[in] rhs
         * @return true
         * @return false
         */
        friend constexpr auto operator<(Z lhs, Fraction rhs) -> bool {
            if (rhs._den == Z(1) || lhs == Z(0)) {
                return lhs < rhs._num;
            }
            std::swap(rhs._den, lhs);
            rhs.normalize2();
            return rhs._den * lhs < rhs._num;
        }

        /**
         * @brief Equal to
         *
         * @param[in] lhs
         * @param[in] rhs
         * @return true
         * @return false
         */
        friend constexpr auto operator==(const Z& lhs, const Fraction& rhs) -> bool {
            return rhs == lhs;
        }

        /**
         * @brief Equal to
         *
         * @param[in] rhs
         * @return true
         * @return false
         */

        /**
         * @brief Equal to
         *
         * @param[in] lhs
         * @param[in] rhs
         * @return true
         * @return false
         */
        constexpr friend auto operator==(Fraction lhs, Fraction rhs) -> bool {
            if (lhs._den == rhs._den) {
                return lhs._num == rhs._num;
            }
            std::swap(lhs._den, rhs._num);
            lhs.normalize2();
            rhs.normalize2();
            return lhs._num * rhs._den == lhs._den * rhs._num;
        }

        /**
         * @brief Less than
         *
         * @param[in] lhs
         * @param[in] rhs
         * @return true
         * @return false
         */
        constexpr friend auto operator<(Fraction lhs, Fraction rhs) -> bool {
            if (lhs._den == rhs._den) {
                return lhs._num < rhs._num;
            }
            std::swap(lhs._den, rhs._num);
            lhs.normalize2();
            rhs.normalize2();
            return lhs._num * rhs._den < lhs._den * rhs._num;
        }

        /**
         * @brief
         *
         * @param[in] rhs
         * @return true
         * @return false
         */
        constexpr auto operator!=(const Fraction& rhs) const -> bool { return !(*this == rhs); }

        /**
         * @brief Greater than
         *
         * @param[in] rhs
         * @return true
         * @return false
         */
        constexpr auto operator>(const Fraction& rhs) const -> bool { return rhs < *this; }

        /**
         * @brief Greater than or euqal to
         *
         * @param[in] rhs
         * @return true
         * @return false
         */
        constexpr auto operator>=(const Fraction& rhs) const -> bool { return !(*this < rhs); }

        /**
         * @brief Less than or equal to
         *
         * @param[in] rhs
         * @return true
         * @return false
         */
        constexpr auto operator<=(const Fraction& rhs) const -> bool { return !(rhs < *this); }

        /**
         * @brief Greater than
         *
         * @param[in] rhs
         * @return true
         * @return false
         */
        constexpr auto operator>(const Z& rhs) const -> bool { return rhs < *this; }

        /**
         * @brief Less than or equal to
         *
         * @param[in] rhs
         * @return true
         * @return false
         */
        constexpr auto operator<=(const Z& rhs) const -> bool { return !(rhs < *this); }

        /**
         * @brief Greater than or equal to
         *
         * @param[in] rhs
         * @return true
         * @return false
         */
        constexpr auto operator>=(const Z& rhs) const -> bool { return !(*this < rhs); }

        /**
         * @brief Greater than
         *
         * @param[in] lhs
         * @param[in] rhs
         * @return true
         * @return false
         */
        friend constexpr auto operator>(const Z& lhs, const Fraction& rhs) -> bool {
            return rhs < lhs;
        }

        /**
         * @brief Less than or equal to
         *
         * @param[in] lhs
         * @param[in] rhs
         * @return true
         * @return false
         */
        friend constexpr auto operator<=(const Z& lhs, const Fraction& rhs) -> bool {
            return !(rhs < lhs);
        }

        /**
         * @brief Greater than or euqal to
         *
         * @param[in] lhs
         * @param[in] rhs
         * @return true
         * @return false
         */
        friend constexpr auto operator>=(const Z& lhs, const Fraction& rhs) -> bool {
            return !(lhs < rhs);
        }

        ///@}

        /**
         * @brief reciprocal
         *
         */
        constexpr void reciprocal() noexcept(std::is_nothrow_swappable_v<Z>) {
            std::swap(this->_num, this->_den);
            this->normalize1();
        }

        /**
         * @brief multiply and assign
         *
         * @param[in] rhs
         * @return Fraction&
         */
        constexpr auto operator*=(Fraction rhs) -> Fraction& {
            std::swap(this->_num, rhs._num);
            this->normalize2();
            rhs.normalize2();
            this->_num *= rhs._num;
            this->_den *= rhs._den;
            return *this;
        }

        /**
         * @brief multiply
         *
         * @param[in] lhs
         * @param[in] rhs
         * @return Fraction
         */
        friend constexpr auto operator*(Fraction lhs, const Fraction& rhs) -> Fraction {
            return lhs *= rhs;
        }

        /**
         * @brief multiply and assign
         *
         * @param[in] rhs
         * @return Fraction&
         */
        constexpr auto operator*=(Z rhs) -> Fraction& {
            std::swap(this->_num, rhs);
            this->normalize2();
            this->_num *= rhs;
            return *this;
        }

        /**
         * @brief multiply
         *
         * @param[in] lhs
         * @param[in] rhs
         * @return Fraction
         */
        friend constexpr auto operator*(Fraction lhs, const Z& rhs) -> Fraction {
            return lhs *= rhs;
        }

        /**
         * @brief multiply
         *
         * @param[in] lhs
         * @param[in] rhs
         * @return Fraction
         */
        friend constexpr auto operator*(const Z& lhs, Fraction rhs) -> Fraction {
            return rhs *= lhs;
        }

        /**
         * @brief divide and assign
         *
         * @param[in] rhs
         * @return Fraction&
         */
        constexpr auto operator/=(Fraction rhs) -> Fraction& {
            std::swap(this->_den, rhs._num);
            this->normalize();
            rhs.normalize2();
            this->_num *= rhs._den;
            this->_den *= rhs._num;
            return *this;
        }

        /**
         * @brief divide
         *
         * @param[in] lhs
         * @param[in] rhs
         * @return Fraction
         */
        friend constexpr auto operator/(Fraction lhs, const Fraction& rhs) -> Fraction {
            return lhs /= rhs;
        }

        /**
         * @brief divide and assign
         *
         * @param[in] rhs
         * @return Fraction&
         */
        constexpr auto operator/=(const Z& rhs) -> Fraction& {
            std::swap(this->_den, rhs);
            this->normalize();
            this->_den *= rhs;
            return *this;
        }

        /**
         * @brief divide
         *
         * @param[in] lhs
         * @param[in] rhs
         * @return Fraction
         */
        friend constexpr auto operator/(Fraction lhs, const Z& rhs) -> Fraction {
            return lhs /= rhs;
        }

        /**
         * @brief divide
         *
         * @param[in] lhs
         * @param[in] rhs
         * @return Fraction
         */
        friend constexpr auto operator/(const Z& lhs, Fraction rhs) -> Fraction {
            rhs.reciprocal();
            return rhs *= lhs;
        }

        /**
         * @brief Negate
         *
         * @return Fraction
         */
        constexpr auto operator-() const -> Fraction {
            auto res = Fraction(*this);
            res._num = -res._num;
            return res;
        }

        /**
         * @brief Add
         *
         * @param[in] rhs
         * @return Fraction
         */
        constexpr auto operator+(const Fraction& rhs) const -> Fraction {
            if (this->_den == rhs._den) {
                return Fraction(this->_num + rhs._num, this->_den);
            }
            const auto common = gcd(this->_den, rhs._den);
            if (common == Z(0)) {
                return Fraction(rhs._den * this->_num + this->_den * rhs._num, Z(0));
            }
            const auto l = this->_den / common;
            const auto r = rhs._den / common;
            auto d = this->_den * r;
            auto n = r * this->_num + l * rhs._num;
            return Fraction(std::move(n), std::move(d));
        }

        /**
         * @brief Subtract
         *
         * @param[in] frac
         * @return Fraction
         */
        constexpr auto operator-(const Fraction& frac) const -> Fraction { return *this + (-frac); }

        /**
         * @brief Add
         *
         * @param[in] frac
         * @param[in] i
         * @return Fraction
         */
        friend constexpr auto operator+(Fraction frac, const Z& i) -> Fraction { return frac += i; }

        /**
         * @brief Add
         *
         * @param[in] i
         * @param[in] frac
         * @return Fraction
         */
        friend constexpr auto operator+(const Z& i, Fraction frac) -> Fraction { return frac += i; }

        /**
         * @brief
         *
         * @param[in] i
         * @return Fraction
         */
        constexpr auto operator-(const Z& i) const -> Fraction { return *this + (-i); }

        /**
         * @brief
         *
         * @param[in] rhs
         * @return Fraction
         */
        constexpr auto operator+=(const Fraction& rhs) -> Fraction& { return *this -= (-rhs); }

        /**
         * @brief
         *
         * @param[in] rhs
         * @return Fraction
         */
        constexpr auto operator-=(const Fraction& rhs) -> Fraction& {
            if (this->_den == rhs._den) {
                this->_num -= rhs._num;
                this->normalize2();
                return *this;
            }

            auto other{rhs};
            std::swap(this->_den, other._num);
            auto common_n = this->normalize2();
            auto common_d = other.normalize2();
            std::swap(this->_den, other._num);
            this->_num = this->cross(other);
            this->_den *= other._den;
            std::swap(this->_den, common_d);
            this->normalize2();
            this->_num *= common_n;
            this->_den *= common_d;
            this->normalize2();
            return *this;
        }

        /**
         * @brief
         *
         * @param[in] i
         * @return Fraction
         */
        constexpr auto operator+=(const Z& i) -> Fraction& { return *this -= (-i); }

        /**
         * @brief
         *
         * @param[in] rhs
         * @return Fraction
         */
        constexpr auto operator-=(const Z& rhs) -> Fraction& {
            if (this->_den == Z(1)) {
                this->_num -= rhs;
                return *this;
            }

            auto other{rhs};
            std::swap(this->_den, other);
            auto common_n = this->normalize2();
            std::swap(this->_den, other);
            this->_num -= other * this->_den;
            this->_num *= common_n;
            this->normalize2();
            return *this;
        }

        /**
         * @brief
         *
         * @param[in] c
         * @param[in] frac
         * @return Fraction
         */
        friend constexpr auto operator-(const Z& c, const Fraction& frac) -> Fraction {
            return c + (-frac);
        }

        /**
         * @brief
         *
         * @param[in] c
         * @param[in] frac
         * @return Fraction
         */
        friend constexpr auto operator+(int&& c, const Fraction& frac) -> Fraction {
            return frac + Z(c);
        }

        /**
         * @brief
         *
         * @param[in] c
         * @param[in] frac
         * @return Fraction
         */
        friend constexpr auto operator-(int&& c, const Fraction& frac) -> Fraction {
            return (-frac) + Z(c);
        }

        /**
         * @brief
         *
         * @param[in] c
         * @param[in] frac
         * @return Fraction<Z>
         */
        friend constexpr auto operator*(int&& c, const Fraction& frac) -> Fraction {
            return frac * Z(c);
        }

        /**
         * @brief
         *
         * @tparam Stream
         * @tparam Z
         * @param[in] os
         * @param[in] frac
         * @return Stream&
         */
        template <typename Stream> friend auto operator<<(Stream& os, const Fraction& frac)
            -> Stream& {
            os << "(" << frac.num() << "/" << frac.den() << ")";
            return os;
        }
    };

    /** @brief Canonical rational type (\f$\mathbb{Q}\f$ over 64-bit integers). */
    using Frac = Fraction<std::int64_t>;

    /**
     * @brief Convert exact rational homogeneous coordinates to integers.
     *
     * Homogeneous coordinates are defined only up to a non-zero scale, so a
     * triple of fractions is equivalent to the integer triple obtained by
     * clearing denominators (least common multiple) and dividing through by
     * the greatest common divisor. The sign is normalized so that the first
     * non-zero coordinate is positive. Unlike integer division, this is exact.
     *
     * @param[in] values  The rational coordinates.
     * @return std::array<std::int64_t, 3>  Integer coordinates proportional to values.
     */
    [[nodiscard]] constexpr auto rationalize(const std::array<Frac, 3>& values)
        -> std::array<std::int64_t, 3> {
        std::int64_t denom = 1;
        for (const auto& v : values) {
            denom = lcm(denom, v.den());
        }
        std::array<std::int64_t, 3> ints{};
        for (std::size_t i = 0; i < values.size(); ++i) {
            ints[i] = values[i].num() * (denom / values[i].den());
        }
        std::int64_t divisor = 0;
        for (const auto v : ints) {
            divisor = gcd(divisor, v);
        }
        if (divisor > 1) {
            for (auto& v : ints) {
                v /= divisor;
            }
        }
        for (const auto v : ints) {
            if (v < 0) {
                for (auto& u : ints) {
                    u = -u;
                }
                break;
            }
            if (v > 0) {
                break;
            }
        }
        return ints;
    }
}  // namespace fun
