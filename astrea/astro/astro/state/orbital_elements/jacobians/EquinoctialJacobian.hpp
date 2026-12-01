/**
 * @file EquinoctialJacobian.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief This file defines the EquinoctialJacobian class and its associated methods.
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

#include <astro/frames.hpp>
#include <astro/state/framework/JacobianInterface.hpp>
#include <astro/state/orbital_elements/Equinoctial.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_>
class EquinoctialJacobian : public JacobianInterface<EquinoctialJacobian<_frame_>, Equinoctial<_frame_>> {
    using BaseType = JacobianInterface<EquinoctialJacobian<_frame_>, Equinoctial<_frame_>>;

    friend std::ostream& operator<<(std::ostream& os, EquinoctialJacobian const& jacobian)
    {
        os << jacobian._elements << " (EquinoctialJacobian)";
        return os;
    }

  public:
    static constexpr auto frame = _frame_;
    using BaseType::BaseType;
    using BaseType::operator=;
};

} // namespace astro
} // namespace astrea