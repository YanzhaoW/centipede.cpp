#pragma once

#include "centipede/data/entrypoint.hpp"
#include "centipede/util/error_code.hpp"
#include "centipede/util/errors.hpp"
#include "centipede/util/return_types.hpp"
#include <concepts>
#include <cstddef>
#include <fstream>
#include <ios>
#include <iterator>
#include <span>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace centipede
{
    /**
     * @brief Concept for Reader class interface
     *
     * All derived reader classes must follow this concept.
     */
    template <typename T>
    concept Reader = requires(T reader) {
        { reader.read_one_entry() } -> std::same_as<ResultError<std::size_t>>;
        { reader.is_end_of_file() } -> std::same_as<bool>;
        { reader.get_current_entry() } -> std::same_as<std::span<const EntryPoint<>>>;
        { reader.init_imp() } -> std::same_as<VoidError>;
    };
} // namespace centipede

namespace centipede::reader
{
    /**
     * @brief Base class for reader classes
     *
     * All derived classes must follow centipede::Reader concept. The inheritance to the derived classes is static by
     * using `deduce this` to call the member functions of the derived classes.
     */
    class Base
    {
      public:
        using BufferType = std::vector<EntryPoint<>>; //!< Type of Buffer

        using EntrySpan = std::span<const BufferType::value_type>;

        /**
         * @brief Sentinel type marking the end of a Binary reader range.
         *
         * The sentinel does not store state itself. End detection is handled by
         * Binary::Iterator, which stops once EOF or an empty read is reached.
         */
        class Sentinel
        {
        };

        /**
         * @brief Input iterator for entry-wise reading of a binary file.
         *
         * The iterator reads entries from the associated Binary reader. On
         * construction, the first entry is read. Each increment reads the next entry.
         *
         * Dereferencing returns an EntrySpan referencing the current entry stored in
         * the reader's internal buffer.
         *
         * Iteration stops automatically once end-of-file is reached or a read error
         * occurs. The final reader state can be queried afterwards via
         * @ref centipede::reader::Binary::get_status "get_status()".
         *
         * The returned span is valid only until the iterator is incremented, because
         * incrementing reads the next entry and resets/reuses the internal buffers.
         */
        template <Reader T>
        class Iterator
        {
          public:
            /**
             * @brief Constructs an iterator for the given Binary reader.
             *
             * Construction performs the first read operation.
             *
             * @param reader_ptr Pointer to the associated Binary reader instance.
             */
            explicit Iterator(T* reader_ptr)
                : reader_{ reader_ptr }
            {
                reader_->status_ = Error::invalid;
                ++(*this);
            }

            using iterator_category = std::input_iterator_tag; //!< Iterator category type.
            using difference_type = std::ptrdiff_t;            //!< Difference type.
            using value_type = EntrySpan;                      //!< Dereferenced value type.
            using reference = const EntrySpan&;                //!< Dereference reference type.

            /**
             * @brief Dereferences the iterator.
             *
             * @return Returns the current EntrySpan.
             */
            auto operator*() const -> const EntrySpan& { return current_; }

            /**
             * @brief Advances the iterator to the next entry.
             *
             * Reads the next entry from the underlying Binary reader and updates the
             * internal state accordingly.
             *
             * @return Reference to the incremented iterator.
             */
            auto operator++() -> Iterator&
            {
                if (reader_->is_end_of_file())
                {
                    reader_->status_ = Error::success;
                    return *this;
                }
                auto result = reader_->read_one_entry();

                if (not result)
                {
                    reader_->status_ = result.error();
                    return *this;
                }

                reader_->increment_entry_counter();
                current_ = reader_->get_current_entry();

                reader_->status_ = Error::invalid;

                return *this;
            }
            /**
             * @brief Post-increment operator.
             *
             * @return Copy of the iterator before incrementing.
             */
            auto operator++(int) -> Iterator
            {
                auto tmp = *this;
                ++(*this);
                return tmp;
            }

            /**
             * @brief Compares iterator against the end sentinel.
             *
             * @return Returns true while iteration is not finished.
             */
            auto operator!=(Sentinel /*unused*/) const noexcept -> bool { return reader_->status_ == Error::invalid; }

            auto operator==(Sentinel sentinel) const noexcept -> bool { return not this->operator!=(sentinel); }

            friend auto operator!=(Sentinel sentinel, const Iterator<T>& obj) noexcept -> bool
            {
                return obj != sentinel;
            }
            friend auto operator==(Sentinel sentinel, const Iterator<T>& obj) noexcept -> bool
            {
                return obj == sentinel;
            }

          private:
            T* reader_{};       //!< Associated Binary reader instance.
            EntrySpan current_; //!< Current iterator value.
        };

        /**
         * @brief Initialization of the reader class
         *
         * This internally calls `init_imp` member function of the caller.
         */
        auto init(this auto&& self) -> VoidError
        {
            self.input_file_.open(self.in_filename_, std::ios::in | std::ios::binary);
            if (not self.input_file_.is_open())
            {
                return make_error("Cannot open the input file {:?}", self.in_filename_);
            }
            return self.init_imp();
        }

        /**
         * @brief Returns an iterator positioned at the first readable entry.
         *
         * @return Iterator initialized with the first entry read from file.
         */
        auto begin(this auto&& self) -> auto { return Iterator<std::remove_cvref_t<decltype(self)>>{ &self }; }

        /**
         * @brief Returns the end sentinel of the Binary reader range.
         *
         * @return Sentinel representing the end of the range.
         */
        auto end(this auto&& /*unused*/) -> Sentinel { return Sentinel{}; }

        /**
         * @brief Returns true if the last read was successful.
         *
         * Note that this while return false on read error as well as incomplete read operation.
         */
        [[nodiscard]] auto is_ok() const -> bool { return get_status() == Error::success; }

        /**
         * @brief Getter of n_entries_
         *
         * @return Total number of entries read by the current instance
         */
        [[nodiscard]] constexpr auto get_n_entries() const -> std::size_t { return n_entries_; }

        /**
         * @brief Returns the current reader status.
         *
         * The status is updated during iteration and after manual read operations.
         *
         * @return
         * - ErrorCode::invalid while iteration/reading is in progress.
         * - ErrorCode::success if iteration finished successfully.
         * - Any other ErrorCode if a read or parsing error occurred.
         */
        [[nodiscard]] auto get_status() const -> ErrorCode { return status_; }

        /**
         * @brief Manually close the input file handle.
         *
         * This function will be called automatically when the destructor is called.
         */
        void close() { input_file_.close(); }

      protected:
        void set_status(const ErrorCode& status) { status_ = status; }

        [[nodiscard]] auto get_file_handle() -> auto& { return input_file_; }

        explicit Base(std::string in_filename)
            : in_filename_{ std::move(in_filename) }
        {
        }

        void increment_entry_counter() { ++n_entries_; }

      private:
        ErrorCode status_;
        std::size_t n_entries_{}; //!< Total number of entries read by this instance
        std::ifstream input_file_;
        std::string in_filename_;
    };

} // namespace centipede::reader
