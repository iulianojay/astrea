/**
 * @file Covariance.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Header file for the Covariance class.
 * @date 2026-12-02
 *
 * @copyright Copyright (c) 2025-2026 Jay Iuliano
 *
 * The GNU Lesser General Public License (LGPL)
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 *
 */
#pragma once

#include "Jacobian.hpp"
#include <iosfwd>
#include <variant>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/frames/definitions/frame_registry.hpp>
#include <astro/frames/framework/frame_concepts.hpp>
#include <astro/state/framework/CovarianceBase.hpp>
#include <astro/state/orbital_elements/Cartesian.hpp>
#include <astro/state/orbital_elements/Equinoctial.hpp>
#include <astro/state/orbital_elements/Keplerian.hpp>
#include <astro/types/concepts.hpp>
#include <astro/types/type_traits.hpp>
#include <astro/types/variant_util.hpp>

namespace astrea {
namespace astro {

/**
 * @brief Type alias for a Cartesian covariance matrix in a given frame.
 *
 * @tparam _frame_ The frame in which the covariance matrix is defined.
 */
template <IsFrame auto _frame_>
using CartesianCovariance = CovarianceBase<Cartesian<_frame_>>;

/**
 * @brief Type alias for a Keplerian covariance matrix in a given frame.
 *
 * @tparam _frame_ The frame in which the covariance matrix is defined.
 */
template <IsFrame auto _frame_>
using KeplerianCovariance = CovarianceBase<Keplerian<_frame_>>;

/**
 * @brief Type alias for an Equinoctial covariance matrix in a given frame.
 *
 * @tparam _frame_ The frame in which the covariance matrix is defined.
 */
template <IsFrame auto _frame_>
using EquinoctialCovariance = CovarianceBase<Equinoctial<_frame_>>;

/**
 * @brief Type alias for a variant type that can hold any of the covariance matrix types.
 *
 * @tparam FrameIndexedTypes Additional frame-indexed covariance types to include in the variant.
 */
template <template <auto> class... FrameIndexedTypes>
using CovarianceVariant = typename detail::tuple_to_variant<typename detail::multi_tuple_cat<
    typename detail::apply_nttp_template<CartesianCovariance, detail::AllRegisteredFrames>::type,
    typename detail::apply_nttp_template<FrameIndexedTypes, detail::AllRegisteredFrames>::type...>::type>::type;

/**
 * @brief Concept to check if a type is a covariance matrix type.
 *
 * This concept checks if a type is a valid covariance matrix type, ensuring it meets
 * the requirements for being default constructible, copyable, movable, destructible,
 * and frame-aware.
 *
 * @tparam T The type to check.
 */
template <typename T>
concept IsCovariance = requires(T) {
    std::is_same<T, remove_cv_ref<T>>::value;
    std::is_default_constructible<T>::value;
    std::is_copy_constructible<T>::value;
    std::is_move_constructible<T>::value;
    std::is_destructible<T>::value;
    requires !std::is_same<T, Covariance>::value;
    requires IsFrameAware<T>;
    typename T::CovarianceTag;
};

/**
 * @brief Wrapper class representing a covariance matrix for orbital elements.
 *
 * This class encapsulates the covariance matrix associated with orbital elements,
 * allowing for operations such as addition, subtraction, and scaling by a scalar.
 */
class Covariance {

    using VariantType = CovarianceVariant<KeplerianCovariance, EquinoctialCovariance>;

    friend std::ostream& operator<<(std::ostream& os, const Covariance& covariance);

  public:
    /**
     * @brief Default constructor initializing to CartesianCovariance<frames::primary>.
     */
    Covariance() :
        _covariance(CartesianCovariance<frames::primary>())
    {
    }

    /**
     * @brief Constructor initializing with CartesianCovariance<frame>.
     *
     * @tparam frame The frame in which the covariance matrix is defined.
     * @param covariance The covariance matrix to initialize with.
     */
    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    Covariance(CartesianCovariance<frame> covariance) :
        _covariance(covariance)
    {
    }

    /**
     * @brief Constructor initializing with KeplerianCovariance<frame>.
     *
     * @tparam frame The frame in which the covariance matrix is defined.
     * @param covariance The covariance matrix to initialize with.
     */
    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    Covariance(KeplerianCovariance<frame> covariance) :
        _covariance(covariance)
    {
    }

    /**
     * @brief Constructor initializing with EquinoctialCovariance<frame>.
     *
     * @tparam frame The frame in which the covariance matrix is defined.
     * @param covariance The covariance matrix to initialize with.
     */
    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    Covariance(EquinoctialCovariance<frame> covariance) :
        _covariance(covariance)
    {
    }

    /**
     * @brief Default destructor for Covariance.
     */
    ~Covariance() = default;

    /**
     * @brief Compares two Covariance objects for equality.
     *
     * @param other Another Covariance object to compare with.
     * @return true if the two Covariance objects are equal
     * @return false if the two Covariance objects are not equal
     */
    bool operator==(const Covariance& other) const;

    /**
     * @brief Adds two Covariance objects.
     *
     * @param other Another Covariance object
     * @return Resultant Covariance sum.
     */
    Covariance operator+(const Covariance& other) const;

    /**
     * @brief Adds another Covariance object to the current one.
     *
     * @param other Another Covariance object
     * @return Reference to the current Covariance object after addition.
     */
    Covariance& operator+=(const Covariance& other);

    /**
     * @brief Subtracts another Covariance object from the current one.
     *
     * @param other Another Covariance object
     * @return Resultant Covariance difference.
     */
    Covariance operator-(const Covariance& other) const;

    /**
     * @brief Subtracts another Covariance object from the current one.
     *
     * @param other Another Covariance object
     * @return Reference to the current Covariance object after subtraction.
     */
    Covariance& operator-=(const Covariance& other);

    /**
     * @brief Multiplies the Covariance by a scalar.
     *
     * @param multiplier Scalar value to multiply with
     * @return Resultant Covariance after multiplication.
     */
    Covariance operator*(const Unitless& multiplier) const;

    /**
     * @brief Multiplies the Covariance by a scalar.
     *
     * @param multiplier Scalar value to multiply with
     * @return Reference to the current Covariance object after multiplication.
     */
    Covariance& operator*=(const Unitless& multiplier);

    /**
     * @brief Divides the Covariance by a scalar.
     *
     * @param divisor Scalar value to divide with
     * @return Resultant Covariance after division.
     */
    Covariance operator/(const Unitless& divisor) const;

    /**
     * @brief Divides the Covariance by a scalar.
     *
     * @param divisor Scalar value to divide with
     * @return Reference to the current Covariance object after division.
     */
    Covariance& operator/=(const Unitless& divisor);

    /**
     * @brief Divides the Covariance by a Time to get a CovarianceRate.
     *
     * @param divisor The Time to divide by.
     * @return CovarianceRate The resulting CovarianceRate after division.
     */
    CovarianceRate operator/(const Time& divisor) const;

    /**
     * @brief Converts the Covariance to a vector of double values.
     *
     * @return std::vector<double> Vector containing the covariance matrix as double values.
     */
    std::vector<double> force_to_double_vector() const;

    /**
     * @brief Extracts the underlying covariance matrix as a variant.
     *
     * @return const VariantType& Reference to the underlying covariance matrix variant.
     */
    const VariantType& extract() const;

    /**
     * @brief Extracts the underlying covariance matrix as a variant.
     *
     * @return VariantType& Reference to the underlying covariance matrix variant.
     */
    VariantType& extract();

    /**
     * @brief Returns the index of the current covariance matrix in the variant.
     *
     * @return std::size_t The index of the current covariance matrix in the variant.
     */
    constexpr std::size_t index() const { return _covariance.index(); }

    /**
     * @brief Returns the set ID for a specific type of covariance matrix.
     *
     * @tparam T The type of covariance matrix.
     * @return std::size_t The set ID for the specified type.
     */
    template <typename T>
    static constexpr std::size_t get_set_id()
    {
        return get_variant_index<VariantType, T, 0>();
    }

  private:
    VariantType _covariance; //!< The underlying variant representing the covariance matrix.
};

} // namespace astro
} // namespace astrea
