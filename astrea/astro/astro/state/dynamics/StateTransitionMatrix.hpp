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
#include <astro/types/type_traits.hpp>
#include <astro/types/variant_util.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_>
using CartesianStm = StmBase<Cartesian<_frame_>, _frame_>;

template <IsFrame auto _frame_>
using KeplerianStm = StmBase<Keplerian<_frame_>, _frame_>;

template <IsFrame auto _frame_>
using EquinoctialStm = StmBase<Equinoctial<_frame_>, _frame_>;

template <template <auto> class... FrameIndexedTypes>
using StmVariant = typename detail::tuple_to_variant<typename detail::multi_tuple_cat<
    typename astrea::astro::detail::apply_nttp_template<CartesianStm, astrea::astro::detail::AllRegisteredFrames>::type,
    typename astrea::astro::detail::apply_nttp_template<FrameIndexedTypes, astrea::astro::detail::AllRegisteredFrames>::type...>::type>::type;

template <typename T>
concept IsFrameAwareStm = requires { T::frame; };

template <typename T>
concept IsStm = requires(T) {
    std::is_same<T, remove_cv_ref<T>>::value;
    std::is_default_constructible<T>::value;
    std::is_copy_constructible<T>::value;
    std::is_move_constructible<T>::value;
    std::is_destructible<T>::value;
    requires !std::is_same<T, StateTransitionMatrix>::value;
    requires IsFrameAwareStm<T>;
    typename T::StmTag;
};

class StateTransitionMatrix {

    using VariantType = StmVariant<KeplerianStm, EquinoctialStm>;

    friend std::ostream& operator<<(std::ostream& os, const StateTransitionMatrix& stm);

  public:
    /**
     * @brief Default constructor for StateTransitionMatrix.
     */
    StateTransitionMatrix() :
        _stm(CartesianStm<frames::primary>())
    {
    }

    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    StateTransitionMatrix(CartesianStm<frame> stm) :
        _stm(stm)
    {
    }

    template <IsFrame auto frame>
        requires(IsRegisteredFrame<frame>)
    StateTransitionMatrix(KeplerianStm<frame> stm) :
        _stm(stm)
    {
    }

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
     * @brief Constructor for StateTransitionMatrix. Uses the provided equations of motion
     *  and state to initialize the STM numerically.
     *
     * @param eom Equations of motion object
     * @param date Current date
     * @param state Current orbital elements state vector
     * @param vehicle Vehicle object
     */
    StateTransitionMatrix(const EquationsOfMotion& eom, const State& state, const Vehicle& vehicle);

    bool operator==(const StateTransitionMatrix& other) const;
    StateTransitionMatrix operator+(const StateTransitionMatrix& other) const;
    StateTransitionMatrix& operator+=(const StateTransitionMatrix& other);
    StateTransitionMatrix operator-(const StateTransitionMatrix& other) const;
    StateTransitionMatrix& operator-=(const StateTransitionMatrix& other);

    StateTransitionMatrix operator*(const Unitless& multiplier) const;
    StateTransitionMatrix& operator*=(const Unitless& multiplier);
    StateTransitionMatrix operator/(const Unitless& divisor) const;
    StateTransitionMatrix& operator/=(const Unitless& divisor);

    OrbitalElements operator*(const OrbitalElements& deltaState) const;

    std::vector<double> force_to_double_vector() const;

    const VariantType& extract() const;
    VariantType& extract();

    constexpr std::size_t index() const { return _stm.index(); }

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
