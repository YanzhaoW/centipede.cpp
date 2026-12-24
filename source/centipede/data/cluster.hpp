#pragma once

#include "centipede/data/arena_allocator.hpp"
#include "centipede/util/common_definitions.hpp"
#include <cassert>
#include <concepts>
#include <cstddef>
#include <vector>

namespace centipede::internal
{

    /**
     * @brief A custom container to store a collection of containers (such as `std::vector`), each of which stores data
     * via the dynamic allocation. These containers are stored vai `std::vector<T>` with an custom allocator to prevent
     * the memory allocation when `clear()` is called.
     *
     * @tparam T The container type.
     */
    template <typename T>
        requires std::constructible_from<T, MemorySegments&>
    class Cluster
    {
      public:
        /**
         * @brief Default constructor taking in the segment binary size.
         *
         * @see internal::MemorySegments
         */
        explicit Cluster(std::size_t segment_size = common::default_arena_segment_size)
            : arena_{ segment_size }
        {
        }

        /**
         * @brief Reserve the memory of top level container.
         */
        auto reserve(std::size_t capacity) { data_.reserve(capacity); }

        /**
         * @brief Push an element constructed with internal arena and default values.
         * @return A non-const reference to the pushed element.
         */
        auto push() -> T& { return data_.emplace_back(arena_); }

        /**
         * @brief Clear the top level vector and reset the arena.
         * @see internal::MemorySegments::reset()
         */
        void reset()
        {
            data_.clear();
            arena_.reset();
        }

        /**
         * @brief Get the capacity of the top level vector.
         */
        [[nodiscard]] auto capacity() const -> std::size_t { return data_.capacity(); }

        /**
         * @brief Get the top level vector.
         */
        [[nodiscard]] auto get_data() const -> const auto& { return data_; }

        /**
         * @brief Get a const reference to the internal arena.
         */
        [[nodiscard]] auto get_arena() const -> const auto& { return arena_; }

      private:
        MemorySegments arena_;
        std::vector<T> data_;
    };
}; // namespace centipede::internal
