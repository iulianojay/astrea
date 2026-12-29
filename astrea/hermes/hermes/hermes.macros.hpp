/**
 * @file hermes.macros.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Macros for the hermes module
 * @date 2026-06-01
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

/**
 * @def _HERMES_ROOT_
 * @brief The root directory of the hermes module, as a string literal; outputs such as plots are written below it
 *
 * It must be defined by the build. If it is not, this header defines a placeholder and fails compilation.
 */
#ifndef _HERMES_ROOT_

#define _HERMES_ROOT_
static_assert(false, "HERMES_ROOT environment variable not set or passed to compiler.");

#endif // _HERMES_ROOT_