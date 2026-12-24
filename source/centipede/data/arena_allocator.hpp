#pragma once

#include "centipede/util/common_definitions.hpp"
#include "centipede/util/common_functions.hpp"
#include <cassert>
#include <cstddef>
#include <memory>
#include <vector>

namespace centipede::internal
{

    /**
     * @brief Arena Memory used by centipede::internal::Cluster
     *
     * The total memory can be separated into multiple segments. The size of each segment is specified by the member
     * variable #segment_size_. This prevents the whole memory to be reallocated and old memory invalidated if the
     * allocated memory is not enough for new data.
     */
    class MemorySegments
    {
      public:
        /**
         * @brief Constructor with an input argument to set the segment size.
         *
         * @param segment_size Size of bytes to be allocated for each segment.
         */
        explicit MemorySegments(std::size_t segment_size = common::default_arena_segment_size)
            : segment_size_{ segment_size }
        {
            auto& segment = memory_.emplace_back();
            segment.resize(segment_size_);
        }

        /**
         * @brief Reset the pointer back to the beginning of the first segment.
         *
         * No memory deallocation.
         */
        void reset()
        {
            segment_idx_ = 0;
            element_idx_ = 0;
        }

        /**
         * @brief Assign the memory for a certain number of the objects of type T
         *
         * No memory deallocation.
         * @tparam T Type of the objects
         * @param number The number of objects
         * @return Pointer the beginning of the memory block.
         */
        template <typename T>
        auto allocate(std::size_t number) -> T*
        {
            const auto n_bytes = sizeof(T) * number;

            assert(n_bytes <= segment_size_);

            while (true)
            {
                auto* ret_ptr = try_allocate_in_alignment<T>(n_bytes);
                if (ret_ptr != nullptr)
                {
                    element_idx_ += n_bytes;
                    return common::start_lifetime_as<T>(ret_ptr);
                }
                grow();
            }
        }

        /**
         * @brief Getter for the binary size of each segment.
         */
        [[nodiscard]] auto get_segment_size() const -> auto { return segment_size_; }

        /**
         * @brief Getter for the element index for the new data.
         */
        [[nodiscard]] auto get_current_element_idx() const -> auto { return element_idx_; }

        /**
         * @brief Getter for the current segment index.
         */
        [[nodiscard]] auto get_current_segment_idx() const -> auto { return segment_idx_; }

      private:
        std::size_t segment_idx_ = 0;
        std::size_t element_idx_ = 0;
        std::size_t segment_size_;
        std::vector<std::vector<std::byte>> memory_;

        void grow()
        {
            ++segment_idx_;
            element_idx_ = 0;
            if (segment_idx_ >= memory_.size())
            {
                auto& segment = memory_.emplace_back();
                segment.resize(segment_size_);
            }
        }

        template <typename T>
        auto try_allocate_in_alignment(std::size_t n_bytes) -> void*
        {
            auto remaining_space = segment_size_ - element_idx_;
            if (remaining_space == 0)
            {
                return nullptr;
            }
            // NOLINTNEXTLINE (cppcoreguidelines-pro-bounds-avoid-unchecked-container-access)
            auto* starting_ptr = static_cast<void*>(&memory_[segment_idx_][element_idx_]);
            auto* ret_ptr = std::align(alignof(T), n_bytes, starting_ptr, remaining_space);
            element_idx_ = segment_size_ - remaining_space;
            return ret_ptr;
        }
    };

    /**
     * @brief Custom allocator to allocate memory from internal::MemorySegments.
     */
    template <typename T>
    class ArenaAllocator
    {
      public:
        using value_type = T;

        /**
         * @brief Default constructor.
         *
         * The stored arena is initialized to be nullptr
         */
        ArenaAllocator() = default;

        /**
         * @brief Constructor taking the reference of an arena.
         *
         * The passed arena is not owned. Only its pointer is stored.
         * @param arena Non-const reference to an arena.
         */
        explicit ArenaAllocator(MemorySegments& arena)
            : arena_{ &arena }
        {
        }

        /**
         * @brief Assign the memory for a certain number of the objects of type T
         *
         * @param n The number of objects
         * @return Pointer the beginning of the memory block. `nullptr` if the internal arena_ is nullptr;
         */
        [[nodiscard]] auto allocate(std::size_t n = 1) -> T*
        {
            if (arena_ == nullptr)
            {
                return nullptr;
            }
            auto* ptr = arena_->allocate<T>(n);
            return ptr;
        }

        /**
         * @brief Restriction of the size of memory to be allocated.
         */
        [[nodiscard]] auto max_size() const -> auto { return arena_->get_segment_size() / sizeof(T); }

        /**
         * @brief deallocation.
         *
         * no-op.
         */
        void deallocate(T* /*unused*/, std::size_t /*unused*/) noexcept {}

        /**
         * @brief Get the const pointer to the internal arena.
         */
        [[nodiscard]] auto get_arena() const -> const auto* { return *arena_; }

      private:
        MemorySegments* arena_ = nullptr;
    };
}; // namespace centipede::internal
