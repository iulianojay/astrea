/**
 * @file Jacobian.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Header file for the Jacobian class.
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
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 *
 */
#pragma once

#include <iosfwd>
#include <variant>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/frames/definitions/frame_registry.hpp>
#include <astro/frames/framework/frame_concepts.hpp>
#include <astro/state/framework/JacobianBase.hpp>
#include <astro/state/orbital_elements/Cartesian.hpp>
#include <astro/state/orbital_elements/Equinoctial.hpp>
#include <astro/state/orbital_elements/Keplerian.hpp>
#include <astro/types/concepts.hpp>
#include <astro/types/type_traits.hpp>
#include <astro/types/variant_util.hpp>

namespace astrea {
namespace astro {

/**
 * @brief Type alias for a Cartesian Jacobian matrix in a given frame.
 *
 * @tparam _frame_ The frame in which the Jacobian matrix is defined.
 */
template <IsFrame auto _frame_>
using CartesianJacobian = JacobianBase<Cartesian<_frame_>>;

/**
 * @brief Type alias for a Keplerian Jacobian matrix in a given frame.
 *
 * @tparam _frame_ The frame in which the Jacobian matrix is defined.
 */
template <IsFrame auto _frame_>
using KeplerianJacobian = JacobianBase<Keplerian<_frame_>>;

/**
 * @brief Type alias for an Equinoctial Jacobian matrix in a given frame.
 *
 * @tparam _frame_ The frame in which the Jacobian matrix is defined.
 */
template <IsFrame auto _frame_>
using EquinoctialJacobian = JacobianBase<Equinoctial<_frame_>>;

/**
 * @brief Variant type for Jacobian matrices.
 *
 * This variant can hold any of the Jacobian matrix types (Cartesian, Keplerian, Equinoctial)
 * expanded over all registered frames. Additional frame-indexed Jacobian types can be added
 * via the FrameIndexedTypes template parameter.
 *
 * @tparam FrameIndexedTypes Additional frame-indexed Jacobian types to include in the variant.
 */
template <template <auto> class... FrameIndexedTypes>
using JacobianVariant = typename detail::tuple_to_variant<typename detail::multi_tuple_cat<
    typename detail::apply_nttp_template<CartesianJacobian, detail::AllRegisteredFrames>::type,
    typename detail::apply_nttp_template<FrameIndexedTypes, detail::AllRegisteredFrames>::type...>::type>::type;

/**
 * @brief Concept to check if a type is a Jacobian matrix type.
 *
 * This concept checks if a type is a valid Jacobian matrix type, ensuring it meets
 * the requirements for being default constructible, copyable, movable, destructible,
 * and frame-aware.
 *
 * @tparam T The type to check.
 */
template <typename T>
concept IsJacobian = requires(T) {
    std::is_same<T, remove_cv_ref<T>>::value;
    std::is_default_constructible<T>::value;
    std::is_copy_constructible<T>::value;
    std::is_move_constructible<T>::value;
    std::is_destructible<T>::value;
    requires !std::is_same<T, Jacobian>::value;
    requires IsFrameAware<T>;
    typename T::JacobianTag;
};

/**
 * @brief Wrapper class representing a Jacobian matrix.
 *
 * This class encapsulates a Jacobian matrix, which can be of different types (Cartesian, Keplerian, Equinoctial)
 * and can be defined in different frames. The underlying type is stored as a variant, allowing for flexible
 * handling of different Jacobian types.
 */
class Jacobian {

    using VariantType = JacobianVariant<KeplerianJacobian, EquinoctialJacobian>;

    friend std::ostream& operator<<(std::ostream& os, const Jacobian& jacobian);

  public:
    /**
     * @brief Default constructor initializing to CartesianJacobian<frames::primary>.
     */
    Jacobian() :
        _jacobian(CartesianJacobian<frames::primary>())
    {
    }

    /**
     * @brief Constructor initializing with CartesianJacobian<frame>.
     *
     * @tparam frame The frame in which the Jacobian matrix is defined.
     * @param jacobian The Jacobian matrix to initialize with.
     */
    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    Jacobian(CartesianJacobian<frame> jacobian) :
        _jacobian(jacobian)
    {
    }

    /**
     * @brief Constructor initializing with KeplerianJacobian<frame>.
     *
     * @tparam frame The frame in which the Jacobian matrix is defined.
     * @param jacobian The Jacobian matrix to initialize with.
     */
    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    Jacobian(KeplerianJacobian<frame> jacobian) :
        _jacobian(jacobian)
    {
    }

    /**
     * @brief Constructor initializing with EquinoctialJacobian<frame>.
     *
     * @tparam frame The frame in which the Jacobian matrix is defined.
     * @param jacobian The Jacobian matrix to initialize with.
     */
    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    Jacobian(EquinoctialJacobian<frame> jacobian) :
        _jacobian(jacobian)
    {
    }

    /**
     * @brief Default destructor for Jacobian.
     */
    ~Jacobian() = default;

    /**
     * @brief Compares two Jacobian objects for equality.
     *
     * @param other Another Jacobian object to compare with.
     * @return true if the two Jacobian objects are equal
     * @return false if the two Jacobian objects are not equal
     */
    bool operator==(const Jacobian& other) const;

    /**
     * @brief Adds two Jacobian objects.
     *
     * @param other Another Jacobian object
     * @return Resultant Jacobian sum.
     */
    Jacobian operator+(const Jacobian& other) const;

    /**
     * @brief Adds another Jacobian object to the current one.
     *
     * @param other Another Jacobian object
     * @return Reference to the current Jacobian object after addition.
     */
    Jacobian& operator+=(const Jacobian& other);

    /**
     * @brief Subtracts another Jacobian object from the current one.
     *
     * @param other Another Jacobian object
     * @return Resultant Jacobian difference.
     */
    Jacobian operator-(const Jacobian& other) const;

    /**
     * @brief Subtracts another Jacobian object from the current one.
     *
     * @param other Another Jacobian object
     * @return Reference to the current Jacobian object after subtraction.
     */
    Jacobian& operator-=(const Jacobian& other);

    /**
     * @brief Multiplies the Jacobian by a scalar.
     *
     * @param multiplier Scalar value to multiply with
     * @return Resultant Jacobian after multiplication.
     */
    Jacobian operator*(const Unitless& multiplier) const;

    /**
     * @brief Multiplies the Jacobian by a scalar.
     *
     * @param multiplier Scalar value to multiply with
     * @return Reference to the current Jacobian object after multiplication.
     */
    Jacobian& operator*=(const Unitless& multiplier);

    /**
     * @brief Divides the Jacobian by a scalar.
     *
     * @param divisor Scalar value to divide with
     * @return Resultant Jacobian after division.
     */
    Jacobian operator/(const Unitless& divisor) const;

    /**
     * @brief Divides the Jacobian by a scalar.
     *
     * @param divisor Scalar value to divide with
     * @return Reference to the current Jacobian object after division.
     */
    Jacobian& operator/=(const Unitless& divisor);

    /**
     * @brief Multiplies the Jacobian by a StateTransitionMatrix.
     *
     * @param stm StateTransitionMatrix to multiply with
     * @return Resultant StateTransitionMatrixRate after multiplication.
     */
    StateTransitionMatrixRate operator*(const StateTransitionMatrix& stm) const;

    /**
     * @brief Transposes the Jacobian matrix.
     *
     * @return Transposed Jacobian matrix.
     */
    Jacobian transpose() const;

    /**
     * @brief Converts the Jacobian to a vector of double values.
     *
     * @return std::vector<double> Vector containing the Jacobian matrix as double values.
     */
    std::vector<double> force_to_double_vector() const;

    /**
     * @brief Extracts the underlying Jacobian as a variant.
     *
     * @return const VariantType& Reference to the underlying Jacobian variant.
     */
    const VariantType& extract() const;

    /**
     * @brief Extracts the underlying Jacobian as a variant.
     *
     * @return VariantType& Reference to the underlying Jacobian variant.
     */
    VariantType& extract();

    /**
     * @brief Returns the index of the current Jacobian in the variant.
     *
     * @return std::size_t The index of the current Jacobian in the variant.
     */
    constexpr std::size_t index() const { return _jacobian.index(); }

    /**
     * @brief Returns the set ID for a specific type of Jacobian.
     *
     * @tparam T The type of Jacobian.
     * @return std::size_t The set ID for the specified type.
     */
    template <typename T>
    static constexpr std::size_t get_set_id()
    {
        return get_variant_index<VariantType, T, 0>();
    }

  private:
    VariantType _jacobian; //!< The underlying variant representing the Jacobian matrix.
};

} // namespace astro
} // namespace astrea
