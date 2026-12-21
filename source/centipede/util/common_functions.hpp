#pragma once
#include <cstddef>

namespace centipede::common
{
    auto calculate_cdf_chisq_q(double chi2, std::size_t ndf) -> double;
}
