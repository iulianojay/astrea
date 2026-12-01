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

#include <variant>

#include <mp-units/concepts.h>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/frames.hpp>
#include <astro/state/framework/ElementMatrix.hpp>
#include <astro/state/framework/StmInterface.hpp>
#include <astro/state/orbital_elements/stms/CartesianStm.hpp>
#include <astro/state/orbital_elements/stms/EquinoctialStm.hpp>
#include <astro/state/orbital_elements/stms/KeplerianStm.hpp>
#include <astro/types/type_traits.hpp>

namespace astrea {
namespace astro {

template <template <auto> class... FrameIndexedTypes>
using StmVariant = typename detail::tuple_to_variant<typename detail::multi_tuple_cat<
    typename detail::apply_nttp_template<Cartesian, detail::AllRegisteredFrames>::type,
    typename detail::apply_nttp_template<FrameIndexedTypes, detail::AllRegisteredFrames>::type...>::type>::type;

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

class StateTransitionMatrix {

    using VariantType = StmVariant<CartesianStm, KeplerianStm, EquinoctialStm>;

  public:
    /**
     * @brief Default constructor for StateTransitionMatrix.
     */
    StateTransitionMatrix() = default;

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

  private:
    VariantType _stm; //!< The underlying variant representing the STM.
};

} // namespace astro
} // namespace astrea
