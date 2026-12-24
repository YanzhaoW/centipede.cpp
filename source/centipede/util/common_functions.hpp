#pragma once

#include <cstddef>
#include <cstring>
#include <new>

namespace centipede::common
{
    auto calculate_cdf_chisq_q(double chi2, std::size_t ndf) -> double;

    template <typename T>
    inline auto start_lifetime_as(void* ptr) -> T*
    {
        std::memmove(ptr, ptr, sizeof(T));
        return std::launder(static_cast<T*>(ptr));
    }
} // namespace centipede::common
