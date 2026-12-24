#include "centipede/data/ValueError.hpp"
#include "centipede/data/cluster.hpp"
#include "centipede/data/entrypoint.hpp"
#include <gtest/gtest.h>

namespace centipede::test
{
    TEST(cluster, constructor)
    {
        auto cluster = internal::Cluster<ClusterEntryPoint>{};

        const auto& arena = cluster.get_arena();

        auto& point = cluster.push();
        EXPECT_EQ(arena.get_current_element_idx(), 0);

        auto g_val = std::pair{ 0, ValueError{ 1.0F, 0.0F } };
        point.set_globals(g_val, g_val, g_val);
        EXPECT_EQ(arena.get_current_element_idx(), 3 * sizeof(decltype(g_val)));
    }
} // namespace centipede::test
