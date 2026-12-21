#include "common_functions.hpp"
#include <cstddef>
#include <unsupported/Eigen/SpecialFunctions>

namespace centipede::common
{
    /**
     * @brief Calculate the CDF value for the chi-square distribution
     *
     * @param chi2 Chi square value
     * @param ndf The number of the degree of freedom
     * @return CDF value
     */
    auto calculate_cdf_chisq_q(double chi2, std::size_t ndf) -> double
    {
        return Eigen::numext::igammac(static_cast<double>(ndf) / 2, chi2 / 2);
    }
} // namespace centipede::common
