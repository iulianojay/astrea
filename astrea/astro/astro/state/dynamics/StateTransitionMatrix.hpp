/**
 * @file StateTransitionMatrix.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Header file for the StateTransitionMatrix class.
 * @date 2025-08-02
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
#include <astro/state/framework/StmBase.hpp>
#include <astro/state/orbital_elements/Cartesian.hpp>
#include <astro/state/orbital_elements/Equinoctial.hpp>
#include <astro/state/orbital_elements/Keplerian.hpp>
#include <astro/types/concepts.hpp>
#include <astro/types/type_traits.hpp>
#include <astro/types/variant_util.hpp>

namespace astrea {
namespace astro {

/**
 * @brief Type alias for a Cartesian state transition matrix in a given frame.
 *
 * @tparam _frame_ The frame in which the state transition matrix is defined.
 */
template <IsFrame auto _frame_>
using CartesianStm = StmBase<Cartesian<_frame_>>;

/**
 * @brief Type alias for a Keplerian state transition matrix in a given frame.
 *
 * @tparam _frame_ The frame in which the state transition matrix is defined.
 */
template <IsFrame auto _frame_>
using KeplerianStm = StmBase<Keplerian<_frame_>>;

/**
 * @brief Type alias for an Equinoctial state transition matrix in a given frame.
 *
 * @tparam _frame_ The frame in which the state transition matrix is defined.
 */
template <IsFrame auto _frame_>
using EquinoctialStm = StmBase<Equinoctial<_frame_>>;

/**
 * @brief Type alias for a variant type that can hold any of the state transition matrix types.
 *
 * @tparam FrameIndexedTypes Additional frame-indexed state transition matrix types to include in the variant.
 */
template <template <auto> class... FrameIndexedTypes>
using StmVariant = typename detail::tuple_to_variant<typename detail::multi_tuple_cat<
    typename astrea::astro::detail::apply_nttp_template<CartesianStm, astrea::astro::detail::AllRegisteredFrames>::type,
    typename astrea::astro::detail::apply_nttp_template<FrameIndexedTypes, astrea::astro::detail::AllRegisteredFrames>::type...>::type>::type;

/**
 * @brief Concept to check if a type is a state transition matrix type.
 *
 * This concept checks if a type is a valid state transition matrix type, ensuring it meets
 * the requirements for being default constructible, copyable, movable, destructible,
 * and frame-aware.
 *
 * @tparam T The type to check.
 */
template <typename T>
concept IsStm = requires(T) {
    std::is_same<T, remove_cv_ref<T>>::value;
    std::is_default_constructible<T>::value;
    std::is_copy_constructible<T>::value;
    std::is_move_constructible<T>::value;
    std::is_destructible<T>::value;
    requires !std::is_same<T, StateTransitionMatrix>::value;
    requires IsFrameAware<T>;
    typename T::StmTag;
};

/**
 * @brief Wrapper class representing a state transition matrix (STM).
 *
 * This class encapsulates a state transition matrix, which can be of different types (Cartesian, Keplerian,
 * Equinoctial) and can be defined in different frames. The underlying type is stored as a variant, allowing for
 * flexible handling of different STM types.
 */
class StateTransitionMatrix {

    using VariantType = StmVariant<KeplerianStm, EquinoctialStm>;

    friend std::ostream& operator<<(std::ostream& os, const StateTransitionMatrix& stm);

  public:
    /**
     * @brief Default constructor for StateTransitionMatrix initializing to CartesianStm<frames::primary>.
     */
    StateTransitionMatrix() :
        _stm(CartesianStm<frames::primary>())
    {
    }

    /**
     * @brief Constructor initializing with a specific STM type.
     *
     * @tparam frame The frame in which the STM is defined.
     * @param stm The state transition matrix to initialize with.
     */
    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    StateTransitionMatrix(CartesianStm<frame> stm) :
        _stm(stm)
    {
    }

    /**
     * @brief Constructor initializing with a specific STM type.
     *
     * @tparam frame The frame in which the STM is defined.
     * @param stm The state transition matrix to initialize with.
     */
    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    StateTransitionMatrix(KeplerianStm<frame> stm) :
        _stm(stm)
    {
    }

    /**
     * @brief Constructor initializing with a specific STM type.
     *
     * @tparam frame The frame in which the STM is defined.
     * @param stm The state transition matrix to initialize with.
     */
    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    StateTransitionMatrix(EquinoctialStm<frame> stm) :
        _stm(stm)
    {
    }

    /**
     * @brief Default destructor for StateTransitionMatrix.
     */
    ~StateTransitionMatrix() = default;

    /**
     * @brief Initializes a StateTransitionMatrix from a given state as an identity matrix of the same type as the state elements.
     *
     * @param state The state from which to initialize the STM.
     * @return StateTransitionMatrix The initialized state transition matrix.
     */
    static StateTransitionMatrix identity(const State& state);

    /**
     * @brief Compares two StateTransitionMatrix objects for equality.
     *
     * @param other Another StateTransitionMatrix object to compare with.
     * @return true if the two StateTransitionMatrix objects are equal
     * @return false if the two StateTransitionMatrix objects are not equal
     */
    bool operator==(const StateTransitionMatrix& other) const;

    /**
     * @brief Adds two StateTransitionMatrix objects.
     *
     * @param other Another StateTransitionMatrix object to add.
     * @return Resultant StateTransitionMatrix after addition.
     */
    StateTransitionMatrix operator+(const StateTransitionMatrix& other) const;

    /**
     * @brief Adds another StateTransitionMatrix object to the current one.
     *
     * @param other Another StateTransitionMatrix object to add.
     * @return Reference to the current StateTransitionMatrix object after addition.
     */
    StateTransitionMatrix& operator+=(const StateTransitionMatrix& other);

    /**
     * @brief Subtracts another StateTransitionMatrix object from the current one.
     *
     * @param other Another StateTransitionMatrix object to subtract.
     * @return Resultant StateTransitionMatrix after subtraction.
     */
    StateTransitionMatrix operator-(const StateTransitionMatrix& other) const;

    /**
     * @brief Subtracts another StateTransitionMatrix object from the current one.
     *
     * @param other Another StateTransitionMatrix object to subtract.
     * @return Reference to the current StateTransitionMatrix object after subtraction.
     */
    StateTransitionMatrix& operator-=(const StateTransitionMatrix& other);

    /**
     * @brief Multiplies the StateTransitionMatrix by a scalar.
     *
     * @param multiplier Scalar value to multiply with
     * @return Resultant StateTransitionMatrix after multiplication.
     */
    StateTransitionMatrix operator*(const Unitless& multiplier) const;

    /**
     * @brief Multiplies the StateTransitionMatrix by a scalar.
     *
     * @param multiplier Scalar value to multiply with
     * @return Reference to the current StateTransitionMatrix object after multiplication.
     */
    StateTransitionMatrix& operator*=(const Unitless& multiplier);

    /**
     * @brief Divides the StateTransitionMatrix by a scalar.
     *
     * @param divisor Scalar value to divide with
     * @return Resultant StateTransitionMatrix after division.
     */
    StateTransitionMatrix operator/(const Unitless& divisor) const;

    /**
     * @brief Divides the StateTransitionMatrix by a scalar.
     *
     * @param divisor Scalar value to divide with
     * @return Reference to the current StateTransitionMatrix object after division.
     */
    StateTransitionMatrix& operator/=(const Unitless& divisor);

    /**
     * @brief Divides the StateTransitionMatrix by a Time to get a StateTransitionMatrixRate.
     *
     * @param divisor The Time to divide by.
     * @return StateTransitionMatrixRate The resulting StateTransitionMatrixRate after division.
     */
    StateTransitionMatrixRate operator/(const Time& divisor) const;

    /**
     * @brief Multiplies the StateTransitionMatrix by a StateTransitionMatrix.
     *
     * @param deltaState Another StateTransitionMatrix object to multiply with
     * @return Resultant StateTransitionMatrix after multiplication.
     */
    OrbitalElements operator*(const OrbitalElements& deltaState) const;

    /**
     * @brief Converts the StateTransitionMatrix to a vector of double.
     *
     * @return std::vector<double> Vector containing the STM as double values.
     */
    std::vector<double> force_to_double_vector() const;

    /**
     * @brief Extracts the underlying state transition matrix as a variant.
     *
     * @return const VariantType& Reference to the underlying state transition matrix variant.
     */
    const VariantType& extract() const;

    /**
     * @brief Extracts the underlying state transition matrix as a variant.
     *
     * @return VariantType& Reference to the underlying state transition matrix variant.
     */
    VariantType& extract();

    /**
     * @brief Returns the index of the current state transition matrix in the variant.
     *
     * @return std::size_t The index of the current state transition matrix in the variant.
     */
    constexpr std::size_t index() const { return _stm.index(); }

    /**
     * @brief Returns the set ID for a specific type of state transition matrix.
     *
     * @tparam T The type of state transition matrix.
     * @return std::size_t The set ID for the specified type.
     */
    template <typename T>
    static constexpr std::size_t get_set_id()
    {
        return get_variant_index<VariantType, T, 0>();
    }

  private:
    VariantType _stm; //!< The underlying variant representing the STM.
};

} // namespace astro
} // namespace astrea
