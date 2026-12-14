

# File Covariance.cpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**dynamics**](dir_4e88cb67f7603239f452bda8b6a29bc7.md) **>** [**Covariance.cpp**](Covariance_8cpp.md)

[Go to the documentation of this file](Covariance_8cpp.md)


```C++
#include <astro/state/dynamics/Covariance.hpp>

#include <stdexcept>

#include <astro/state/dynamics/CovarianceRate.hpp>
#include <astro/state/dynamics/Jacobian.hpp>

namespace astrea {
namespace astro {

std::ostream& operator<<(std::ostream& os, const Covariance& covariance)
{
    std::visit([&os](const auto& x) { os << x; }, covariance._covariance);
    return os;
}

bool Covariance::operator==(const Covariance& other) const
{
    if (_covariance.index() != other._covariance.index()) [[unlikely]] { return false; }
    return std::visit(
        [&](const auto& x) -> bool {
            using T       = std::remove_cvref_t<decltype(x)>;
            const auto& y = std::get<T>(other._covariance);
            return x == y;
        },
        _covariance
    );
}

Covariance Covariance::operator+(const Covariance& other) const
{
    return std::visit(
        [&](const auto& x) -> Covariance {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._covariance)) {
                throw std::runtime_error("Cannot perform operations on covariances from different element sets.");
            }
            return x + std::get<T>(other._covariance);
        },
        _covariance
    );
}

Covariance& Covariance::operator+=(const Covariance& other)
{
    std::visit(
        [&](auto& x) {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._covariance)) {
                throw std::runtime_error("Cannot perform operations on covariances from different element sets.");
            }
            x += std::get<T>(other._covariance);
        },
        _covariance
    );
    return *this;
}

Covariance Covariance::operator-(const Covariance& other) const
{
    return std::visit(
        [&](const auto& x) -> Covariance {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._covariance)) {
                throw std::runtime_error("Cannot perform operations on covariances from different element sets.");
            }
            return x - std::get<T>(other._covariance);
        },
        _covariance
    );
}

Covariance& Covariance::operator-=(const Covariance& other)
{
    std::visit(
        [&](auto& x) {
            using T = std::remove_cvref_t<decltype(x)>;
            if (!std::holds_alternative<T>(other._covariance)) {
                throw std::runtime_error("Cannot perform operations on covariances from different element sets.");
            }
            x -= std::get<T>(other._covariance);
        },
        _covariance
    );
    return *this;
}

Covariance Covariance::operator*(const Unitless& multiplier) const
{
    return std::visit([&](const auto& x) -> Covariance { return x * multiplier; }, _covariance);
}

Covariance& Covariance::operator*=(const Unitless& multiplier)
{
    std::visit([&](auto& x) { x *= multiplier; }, _covariance);
    return *this;
}

Covariance Covariance::operator/(const Unitless& divisor) const
{
    return std::visit([&](const auto& x) -> Covariance { return x / divisor; }, _covariance);
}

Covariance& Covariance::operator/=(const Unitless& divisor)
{
    std::visit([&](auto& x) { x /= divisor; }, _covariance);
    return *this;
}

std::vector<double> Covariance::force_to_double_vector() const
{
    return std::visit([&](const auto& x) -> std::vector<double> { return x.force_to_double_vector(); }, _covariance);
}

const Covariance::VariantType& Covariance::extract() const { return _covariance; }

Covariance::VariantType& Covariance::extract() { return _covariance; }

} // namespace astro
} // namespace astrea
```


