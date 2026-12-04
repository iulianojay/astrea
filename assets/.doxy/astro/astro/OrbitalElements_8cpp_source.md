

# File OrbitalElements.cpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**orbital\_elements**](dir_6eb62f1e639545772a8b9a71f7b1d0b7.md) **>** [**OrbitalElements.cpp**](OrbitalElements_8cpp.md)

[Go to the documentation of this file](OrbitalElements_8cpp.md)


```C++
/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2025-2026 Jay Iuliano
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 */

#include <astro/state/orbital_elements/OrbitalElements.hpp>

#include <cassert>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

#include <mp-units/math.h>

#include <math/operations.hpp>

using namespace mp_units;

namespace astrea {
namespace astro {

std::ostream& operator<<(std::ostream& os, const OrbitalElements& elements)
{
    std::visit([&os](const auto& x) { os << x; }, elements._elements);
    return os;
}

bool OrbitalElements::operator==(const OrbitalElements& other) const
{
    if (_elements.index() != other.extract().index()) [[unlikely]] { return false; }
    return std::visit(
        [&](const auto& x) -> bool {
            using T       = std::remove_cvref_t<decltype(x)>;
            const auto& y = std::get<T>(other._elements);
            return x == y;
        },
        _elements
    );
}

OrbitalElements OrbitalElements::operator+(const OrbitalElements& other) const
{
    return std::visit(
        [&](const auto& x) -> OrbitalElements {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._elements)) { throw_mismatched_types(); }
            const auto& y = std::get<T>(other._elements);
            return x + y;
        },
        _elements
    );
}
OrbitalElements& OrbitalElements::operator+=(const OrbitalElements& other)
{
    std::visit(
        [&](auto& x) {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._elements)) { throw_mismatched_types(); }
            const auto& y = std::get<T>(other._elements);
            x += y;
        },
        _elements
    );
    return *this;
}

OrbitalElements OrbitalElements::operator-(const OrbitalElements& other) const
{
    return std::visit(
        [&](const auto& x) -> OrbitalElements {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._elements)) { throw_mismatched_types(); }
            const auto& y = std::get<T>(other._elements);
            return x - y;
        },
        _elements
    );
}
OrbitalElements& OrbitalElements::operator-=(const OrbitalElements& other)
{
    std::visit(
        [&](auto& x) {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._elements)) { throw_mismatched_types(); }
            const auto& y = std::get<T>(other._elements);
            x -= y;
        },
        _elements
    );
    return *this;
}

OrbitalElements OrbitalElements::operator*(const Unitless& multiplier) const
{
    return std::visit([&](const auto& x) -> OrbitalElements { return x * multiplier; }, _elements);
}
OrbitalElements& OrbitalElements::operator*=(const Unitless& multiplier)
{
    std::visit([&](auto& x) { x *= multiplier; }, _elements);
    return *this;
}

OrbitalElementPartials OrbitalElements::operator/(const Time& time) const
{
    return std::visit(
        [&](const auto& x) -> OrbitalElementPartials {
            using T = std::remove_cvref_t<decltype(x)>;
            if constexpr (std::is_same_v<T, Cartesian<T::frame>>) {
                return OrbitalElementPartials(CartesianPartial<T::frame>(x / time));
            }
            else if constexpr (std::is_same_v<T, Keplerian<T::frame>>) {
                return OrbitalElementPartials(KeplerianPartial<T::frame>(x / time));
            }
            else {
                return OrbitalElementPartials(EquinoctialPartial<T::frame>(x / time));
            }
        },
        _elements
    );
}
OrbitalElements OrbitalElements::operator/(const Unitless& divisor) const
{
    return std::visit([&](const auto& x) -> OrbitalElements { return x / divisor; }, _elements);
}
OrbitalElements& OrbitalElements::operator/=(const Unitless& divisor)
{
    std::visit([&](auto& x) { x /= divisor; }, _elements);
    return *this;
}

std::vector<double> OrbitalElements::force_to_double_vector() const
{
    return std::visit([&](const auto& x) -> std::vector<double> { return x.force_to_double_vector(); }, _elements);
}

OrbitalElements
    OrbitalElements::interpolate(const Time& thisTime, const Time& otherTime, const OrbitalElements& other, const Time& targetTime) const
{
    return std::visit(
        [&](const auto& x) -> OrbitalElements {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<std::remove_cvref_t<decltype(x)>>(other._elements)) {
                throw_mismatched_types();
            }
            const auto& y = std::get<T>(other._elements);
            return x.interpolate(thisTime, otherTime, y, targetTime);
        },
        _elements
    );
}

const OrbitalElements::ElementVariant& OrbitalElements::extract() const { return _elements; }
OrbitalElements::ElementVariant& OrbitalElements::extract() { return _elements; }

OrbitalElements& OrbitalElements::convert_to_set(const std::size_t idx, const Date& epoch, const GravParam& mu)
{
    *this = convert_to_set_impl(idx, epoch, mu);
    return *this;
}

OrbitalElements OrbitalElements::convert_to_set(const std::size_t idx, const Date& epoch, const GravParam& mu) const
{
    return convert_to_set_impl(idx, epoch, mu);
}

OrbitalElements OrbitalElements::convert_to_set_impl(const std::size_t idx, const Date& epoch, const GravParam& mu) const
{
    return [&]<std::size_t... Is>(std::index_sequence<Is...>) -> OrbitalElements {
        OrbitalElements result;
        bool found =
            ((Is == idx ? (result = in_element_set<std::variant_alternative_t<Is, ElementVariant>>(epoch, mu), true) : false) || ...);
        if (!found) throw std::runtime_error("Unrecognized element set requested.");
        return result;
    }(std::make_index_sequence<std::variant_size_v<ElementVariant>>{});
}

OrbitalElements OrbitalElements::from_double_vector(const std::vector<double>& vec, const std::size_t idx)
{
    return [&]<std::size_t... Is>(std::index_sequence<Is...>) -> OrbitalElements {
        OrbitalElements result;
        bool found =
            ((Is == idx ? (result = OrbitalElements(std::variant_alternative_t<Is, ElementVariant>::from_double_vector(vec)), true) : false) ||
             ...);
        if (!found) throw std::runtime_error("Invalid orbital element set index for from_double_vector.");
        return result;
    }(std::make_index_sequence<std::variant_size_v<ElementVariant>>{});
}


OrbitalElements OrbitalElementPartials::operator*(const Time& time) const
{
    return std::visit(
        [&](const auto& x) -> OrbitalElements {
            using PartialT = std::remove_cvref_t<decltype(x)>;
            if constexpr (std::is_same_v<PartialT, CartesianPartial<PartialT::frame>>) {
                return OrbitalElements(Cartesian<PartialT::frame>(x * time));
            }
            else if constexpr (std::is_same_v<PartialT, KeplerianPartial<PartialT::frame>>) {
                return OrbitalElements(Keplerian<PartialT::frame>(x * time));
            }
            else {
                return OrbitalElements(Equinoctial<PartialT::frame>(x * time));
            }
        },
        _elements
    );
}

std::ostream& operator<<(std::ostream& os, const OrbitalElementPartials& elements)
{
    std::visit([&os](const auto& x) { os << x; }, elements._elements);
    return os;
}

const OrbitalElementPartials::PartialVariant& OrbitalElementPartials::extract() const { return _elements; }

OrbitalElementPartials::PartialVariant& OrbitalElementPartials::extract() { return _elements; }

std::vector<double> OrbitalElementPartials::force_to_double_vector() const
{
    return std::visit([&](const auto& x) -> std::vector<double> { return x.force_to_double_vector(); }, _elements);
}

void throw_mismatched_types()
{
    throw std::runtime_error(
        "Cannot perform operations on orbital elements from different "
        "element sets."
    );
}

} // namespace astro
} // namespace astrea
```


