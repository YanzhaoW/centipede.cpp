#include "centipede/data/ValueError.hpp"
#include "centipede/data/arena_allocator.hpp"
#include <cstdint>
#include <gtest/gtest.h>
#include <vector>

namespace centipede::test
{
    TEST(allocator, constructor_float)
    {
        auto arena = internal::MemorySegments{};
        [[maybe_unused]] auto allocator = internal::ArenaAllocator<float>{ arena };
    }

    TEST(allocator, constructor_value_error)
    {

        auto arena = internal::MemorySegments{};
        [[maybe_unused]] auto allocator = internal::ArenaAllocator<ValueErrorD>{ arena };
    }

    TEST(allocator, allocate)
    {
        const auto n_objs = 4;
        const auto n_max_objs = 128;
        using InputType = ValueErrorD;

        auto arena = internal::MemorySegments{ n_max_objs * sizeof(InputType) };
        auto allocator = internal::ArenaAllocator<InputType>{ arena };

        [[maybe_unused]] auto* obj = allocator.allocate(n_objs);

        const auto byte_size = n_objs * sizeof(InputType);

        EXPECT_EQ(arena.get_current_segment_idx(), 0);
        EXPECT_EQ(arena.get_current_element_idx(), byte_size);
    }

    TEST(allocator, allocate_aligned)
    {
        auto arena = internal::MemorySegments{};
        auto allocator1 = internal::ArenaAllocator<std::uint16_t>{ arena };
        auto allocator2 = internal::ArenaAllocator<std::uint32_t>{ arena };

        [[maybe_unused]] auto* obj1 = allocator1.allocate();

        EXPECT_EQ(arena.get_current_segment_idx(), 0);
        EXPECT_EQ(arena.get_current_element_idx(), sizeof(std::uint16_t));

        [[maybe_unused]] auto* obj2 = allocator2.allocate();

        EXPECT_EQ(arena.get_current_segment_idx(), 0);
        EXPECT_NE(arena.get_current_element_idx(), sizeof(std::uint16_t) + sizeof(std::uint32_t));
        EXPECT_EQ(arena.get_current_element_idx(), 2 * sizeof(std::uint32_t));
    }

    TEST(allocator, new_segment)
    {
        using InputType = std::uint64_t;
        constexpr auto max_size = 10;
        auto arena = internal::MemorySegments{ max_size * sizeof(InputType) };
        auto allocator = internal::ArenaAllocator<InputType>{ arena };

        [[maybe_unused]] auto* obj = allocator.allocate(max_size);

        EXPECT_EQ(arena.get_current_segment_idx(), 0);
        EXPECT_EQ(arena.get_current_element_idx(), max_size * sizeof(InputType));

        obj = allocator.allocate();
        EXPECT_EQ(arena.get_current_segment_idx(), 1);
        EXPECT_EQ(arena.get_current_element_idx(), sizeof(InputType));
    }

    TEST(allocator, vector)
    {
        auto arena = internal::MemorySegments{};
        using InputType = std::uint64_t;
        auto allocator = internal::ArenaAllocator<InputType>{ arena };

        auto vec = std::vector<InputType, internal::ArenaAllocator<InputType>>{ allocator };

        vec.reserve(2);

        EXPECT_EQ(arena.get_current_element_idx(), 2 * sizeof(InputType));

        vec.reserve(1);

        EXPECT_EQ(arena.get_current_element_idx(), 2 * sizeof(InputType));
    }

    TEST(allocator, new_segment_vector)
    {
        using InputType = std::uint64_t;
        constexpr auto max_size = 10UZ;
        auto arena = internal::MemorySegments{ max_size * sizeof(InputType) };
        auto allocator = internal::ArenaAllocator<InputType>{ arena };

        auto vec = std::vector<InputType, internal::ArenaAllocator<InputType>>{ allocator };

        vec.reserve(max_size);
        EXPECT_EQ(arena.get_current_segment_idx(), 0);

        auto vec2 = std::vector<InputType, internal::ArenaAllocator<InputType>>{ allocator };
        vec2.reserve(max_size);
        EXPECT_EQ(arena.get_current_segment_idx(), 1);
    }

    TEST(allocator, reset)
    {
        using InputType = std::uint64_t;
        constexpr auto max_size = 10UZ;
        auto arena = internal::MemorySegments{ max_size * sizeof(InputType) };
        auto allocator = internal::ArenaAllocator<InputType>{ arena };

        auto vec = std::vector<InputType, internal::ArenaAllocator<InputType>>{ allocator };

        vec.resize(max_size);
        EXPECT_EQ(arena.get_current_segment_idx(), 0);

        auto* data_ptr = vec.data();

        arena.reset();
        auto vec2 = std::vector<InputType, internal::ArenaAllocator<InputType>>{ allocator };
        vec2.resize(max_size);
        EXPECT_EQ(arena.get_current_segment_idx(), 0);
        EXPECT_TRUE(data_ptr == vec.data());
    }

    TEST(allocator, null_ptr)
    {
        auto allocator = internal::ArenaAllocator<float>{};
        auto* obj = allocator.allocate();
        EXPECT_TRUE(obj == nullptr);
    }
} // namespace centipede::test
