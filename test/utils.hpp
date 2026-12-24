#pragma once

#include "centipede/data/ValueError.hpp"
#include "centipede/data/entrypoint.hpp"
#include <algorithm>
#include <cstddef>
#include <random>
#include <ranges>
#include <utility>
#include <vector>

namespace centipede::test
{
    constexpr auto DEFAULT_N_GLOBALS = 4;
    constexpr auto DEFAULT_N_LOCALS = 4;
    constexpr auto DEFAULT_MAX_GLOBAL_ID = 20;
    constexpr auto MAX_VAL = 10.;
    namespace sv = std::views;
    namespace sr = std::ranges;

    // NOLINTBEGIN (bugprone-easily-swappable-parameters)
    inline void generate_random_entry_points(std::vector<EntryPoint<>>& out,
                                             std::size_t n_points,
                                             int n_globals = DEFAULT_N_GLOBALS,
                                             int n_locals = DEFAULT_N_LOCALS,
                                             float err_ratio = 10.)
    // NOLINTEND (bugprone-easily-swappable-parameters)
    {
        static auto rand_dev = std::random_device{};
        static auto engine = std::mt19937{ rand_dev() };
        static auto value_gen = std::uniform_real_distribution<float>(1., MAX_VAL);
        static auto global_ids = sv::iota(0, DEFAULT_MAX_GLOBAL_ID) | sr::to<std::vector<int>>();

        if (n_points > out.size())
        {
            out.resize(n_points);
        }

        for (auto& entrypoint : out)
        {
            entrypoint.reset();

            entrypoint.set_measurement(ValueError{ value_gen(engine), value_gen(engine) });
            sr::shuffle(global_ids, engine);
            entrypoint.set_globals(global_ids | std::views::take(n_globals) |
                                   std::views::transform(
                                       [err_ratio](auto index) -> auto
                                       {
                                           const auto value = value_gen(engine);
                                           const auto error = (err_ratio == 0.F) ? 0.F : value / err_ratio;
                                           return std::pair{ index, ValueError{ value, error } };
                                       }));
            entrypoint.set_locals(std::views::iota(0, n_locals) | std::views::transform(
                                                                      [err_ratio](auto) -> auto
                                                                      {
                                                                          const auto value = value_gen(engine);
                                                                          const auto error = (err_ratio == 0.F)
                                                                                                 ? 0.F
                                                                                                 : value / err_ratio;
                                                                          return ValueError{ value, error };
                                                                      }));
        }
    }

    // NOLINTNEXTLINE (bugprone-easily-swappable-parameters)
    inline auto generate_random_entry_points(std::size_t n_points,
                                             int n_globals = DEFAULT_N_GLOBALS,
                                             int n_locals = DEFAULT_N_LOCALS,
                                             float err_ratio = 10.) -> std::vector<EntryPoint<>>
    {
        auto vec = std::vector<EntryPoint<>>{};
        generate_random_entry_points(vec, n_points, n_globals, n_locals, err_ratio);
        return vec;
    }

} // namespace centipede::test
