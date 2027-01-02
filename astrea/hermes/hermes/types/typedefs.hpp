/**
 * @file typedefs.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Common type aliases for the hermes module
 * @date 2026-04-24
 *
 * @copyright Copyright (c) 2026 Jay Iuliano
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

#include <functional>
#include <optional>

#include <pagmo/types.hpp>

namespace astrea {
namespace hermes {

/**
 * @brief A type alias for an optional reference.
 *
 * @tparam T The referenced type
 */
template <typename T>
using OptionalRef = std::optional<std::reference_wrapper<T>>;

/**
 * @brief A type alias for a vector of doubles, matching pagmo's decision and fitness vectors.
 */
using DoubleVector = pagmo::vector_double;

} // namespace hermes
} // namespace astrea