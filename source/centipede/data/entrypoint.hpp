#pragma once

#include "centipede/data/ValueError.hpp"
#include "centipede/data/arena_allocator.hpp"
#include "centipede/data/entrypoint_base.hpp"
#include "centipede/util/formatter_helper.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <format>
#include <iterator>
#include <memory>
#include <ranges>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace centipede
{
    /**
     * @brief Structure of a entrypoint with dynamic sizes.
     *
     * Values of local and global derivative are store in `std::vector`. Values are added to the vector via the setters
     * or #add_local and #add_global methods. It's highly recommended to reserve the memory first for the underlying
     * data to avoid the memory reallocation.
     */
    template <std::size_t NLocals = internal::DYNAMIC_SIZE,
              std::size_t NGlobals = internal::DYNAMIC_SIZE,
              template <class> typename Allocator = std::allocator>
    class EntryPoint : public internal::EntryPointBase
    {
      public:
        using LocalDerivs =
            std::vector<ValueError<data_type>, Allocator<ValueError<data_type>>>; //!< Data type of local deriv array.
        using GlobalDerivs =
            std::vector<std::pair<uint32_t, ValueError<data_type>>,
                        Allocator<std::pair<uint32_t, ValueError<data_type>>>>; //!< Data type of global deriv array.

        /**
         * @brief Default constructor.
         *
         * All values are initialized to the default values.
         *
         */
        EntryPoint() = default;

        explicit EntryPoint(internal::MemorySegments& arena)
            : locals_{ typename LocalDerivs::allocator_type{ arena } }
            , globals_{ typename GlobalDerivs::allocator_type{ arena } }
        {
        }

        template <std::size_t NLs, std::size_t NGs>
        explicit EntryPoint(const EntryPoint<NLs, NGs>& entrypoint)
        {
            set_measurement(entrypoint.get_measurement());
            set_globals(entrypoint.get_globals());
            set_locals(entrypoint.get_locals());
        }

        /**
         * @name Getters
         * @{
         */

        /**
         * @brief Getter for local parameter sizes.
         * @return Sizes of local parameters.
         */
        [[nodiscard]] auto get_n_locals() const -> std::size_t { return locals_.size(); }

        /**
         * @brief Getter for global parameter sizes.
         * @return Sizes of global parameters.
         */
        [[nodiscard]] auto get_n_globals() const -> std::size_t { return globals_.size(); }

        /**
         * @}
         */

        /**
         * @brief Add a value_error to the local derivatives.
         * @param value_error Local derivative value with its uncertainty.
         * @return Non-const reference to this object.
         */
        constexpr auto add_local(internal::ValueErrorConvertible<data_type> auto value_error) -> auto&
        {
            locals_.emplace_back(value_error);
            return *this;
        }

        /**
         * @brief Add a value and an error to the local derivatives.
         * @param value Local coefficient value.
         * @param error Uncertainty of the value.
         * @return Non-const reference to this object.
         */
        constexpr auto add_local(std::convertible_to<data_type> auto value, std::convertible_to<data_type> auto error)
            -> auto&
        {
            locals_.emplace_back(static_cast<data_type>(value), static_cast<data_type>(error));
            return *this;
        }

        /**
         * @brief Add an index-value pair to the global derivatives.
         * @param index Global parameter ID (0-based indexing).
         * @param value Global derivative value with uncertainty.
         * @return Non-const reference to this object.
         */
        constexpr auto add_global(std::integral auto index, internal::ValueErrorConvertible<data_type> auto value)
            -> auto&
        {
            globals_.emplace_back(static_cast<uint32_t>(index), value);
            return *this;
        }

        /**
         * @brief Add an index-value pair to the global derivatives.
         * @param index Global parameter ID (0-based indexing).
         * @param value Global derivative value with uncertainty.
         * @return Non-const reference to this object.
         */
        constexpr auto add_global(std::integral auto index,
                                  std::convertible_to<data_type> auto value,
                                  std::convertible_to<data_type> auto error) -> auto&
        {
            globals_.emplace_back(
                static_cast<uint32_t>(index),
                ValueError<data_type>{ static_cast<data_type>(value), static_cast<data_type>(error) });
            return *this;
        }

        /// @cond
        using internal::EntryPointBase::set_globals;
        using internal::EntryPointBase::set_locals;
        /// @endcond

        /**
         * @name Setters
         * @{
         */

        /**
         * @brief Set global derivative values from a view.
         *
         * The view must reference a std::pair, which must satisfy EntryPointGlobalIdxPair concept. The global
         * derivative values are emptied before being set by the new values.
         *
         * @tparam View Types of the view.
         * @param view View object.
         * @return Universal reference to the caller.
         */
        template <std::ranges::input_range View>
            requires EntryPointGlobalIdxPair<std::ranges::range_value_t<View>, data_type>
        constexpr auto set_globals(View&& view) -> auto&&
        {
            globals_.clear();
            globals_.reserve(static_cast<std::size_t>(std::ranges::distance(view)));
            std::ranges::copy(std::forward<View>(view) |
                                  std::views::transform(
                                      [](const auto& idx_ele) -> auto
                                      { return std::pair{ idx_ele.first, ValueError<data_type>{ idx_ele.second } }; }),
                              std::back_inserter(globals_));
            return *this;
        }

        /**
         * @brief Set local derivative values from a view.
         *
         * The view must reference a value of DataType. The local derivate values are emptied before being set by the
         * new values.
         *
         * @tparam View Types of the view.
         * @param view View object.
         * @return Universal reference to the caller.
         */
        template <typename View>
            requires internal::ValueErrorConvertible<std::ranges::range_value_t<View>, data_type>
        constexpr auto set_locals(View&& view) -> auto&&
        {
            locals_.clear();
            locals_.reserve(static_cast<std::size_t>(std::ranges::distance(view)));
            std::ranges::copy(
                std::forward<View>(view) |
                    std::views::transform([](const auto& ele) -> auto { return ValueError<data_type>{ ele }; }),
                std::back_inserter(locals_));
            return *this;
        }
        /**
         * @}
         */

        /**
         * @brief Set the capacity of the vector storing the local derivatives
         * @param size New capacity value.
         * @return Non-const reference to this object.
         */
        constexpr auto reserve_locals(std::size_t size) -> auto&
        {
            locals_.reserve(size);
            return *this;
        }

        /**
         * @brief Set the capacity of the vector storing the global derivatives
         * @param size New capacity value.
         * @return Non-const reference to this object.
         */
        constexpr auto reserve_globals(std::size_t size) -> auto&
        {
            globals_.reserve(size);
            return *this;
        }

        template <std::size_t n_locals, std::size_t n_globals, template <class> typename allocator>
        constexpr auto operator=(const EntryPoint<n_locals, n_globals, allocator>& other) -> auto&
        {
            set_measurement(other.get_measurement());
            reserve_locals(other.get_locals().size());
            reserve_globals(other.get_globals().size());
            set_globals(other.get_globals());
            set_locals(other.get_locals());
            return *this;
        }

        /**
         * @brief Default spaceship comparison.
         */
        constexpr auto operator<=>(const EntryPoint<NLocals, NGlobals, Allocator>& other) const = default;

      private:
        friend EntryPointBase;
        LocalDerivs locals_;   //!< Local derivatives.
        GlobalDerivs globals_; //!< Global label and derivatives pair. The label is using **0-based indexing**.

        template <internal::ValueErrorConvertible<data_type>... DataTypes>
        constexpr void set_locals_imp(DataTypes... locals)
        {
            locals_.clear();
            locals_.reserve(sizeof...(locals));
            (locals_.push_back(ValueError<data_type>(locals)), ...);
        }

        template <EntryPointGlobalIdxPair<data_type>... DataTypes>
        constexpr void set_globals_imp(DataTypes... globals)
        {
            globals_.clear();
            globals_.reserve(sizeof...(globals));
            (globals_.emplace_back(static_cast<uint32_t>(globals.first), ValueError<data_type>(globals.second)), ...);
        }

        constexpr void reset_derivs()
        {
            locals_.clear();
            globals_.clear();
        }
    };

    using ClusterEntryPoint = EntryPoint<internal::DYNAMIC_SIZE, internal::DYNAMIC_SIZE, internal::ArenaAllocator>;

    template <typename T>
    using Void = std::void_t<T>;

    /**
     * @brief Structure of a entrypoint with static sizes.
     *
     * Entrypoint contains the derivatives of local and global parameters, together with measurement and sigma
     * values. The values are stored locally.
     * @anchor NLocals_DY_Entrypoint
     * @tparam NLocals Number of local parameters.
     * @anchor NGlobals_DY_Entrypoint
     * @tparam NGlobals Number of global parameters.
     */
    template <std::size_t NLocals, std::size_t NGlobals>
        requires(NLocals < internal::DYNAMIC_SIZE and NGlobals < internal::DYNAMIC_SIZE)
    class EntryPoint<NLocals, NGlobals, Void> : public internal::EntryPointBase
    {
      public:
        using LocalDerivs = std::array<ValueError<data_type>, NLocals>; //!< Data type of local deriv array.
        using GlobalDerivs =
            std::array<std::pair<uint32_t, ValueError<data_type>>, NGlobals>; //!< Data type of global deriv array.

        /**
         * @brief Default constructor.
         *
         * All values are initialized to the default values.
         *
         * @see Config
         */
        EntryPoint() = default;

        /// @cond
        using internal::EntryPointBase::set_globals;
        using internal::EntryPointBase::set_locals;
        /// @endcond

        /**
         * @name Getters
         * @{
         */

        /**
         * @brief Getter for local parameter sizes.
         * @return Sizes of local parameters.
         */
        [[nodiscard]] auto get_n_locals() const -> std::size_t { return NLocals; }

        /**
         * @brief Getter for global parameter sizes.
         * @return Sizes of global parameters.
         */
        [[nodiscard]] auto get_n_globals() const -> std::size_t { return NGlobals; }

        /**
         * @}
         */

        /**
         * @brief Default spaceship comparison.
         */
        constexpr auto operator<=>(const EntryPoint<NLocals, NGlobals, Void>& other) const = default;

        /**
         * @name Setters
         * @{
         */

        /**
         * @brief Set global derivative values from a view.
         *
         * The view must reference a std::pair, which must satisfy EntryPointGlobalIdxPair concept. The size of the
         * input view is assumed to be larger or equal to @ref NGlobals_DY_Entrypoint "NGlobals".
         *
         * @tparam View Types of the view.
         * @param view View object.
         * @return Universal reference to the caller.
         */
        template <std::ranges::input_range View>
            requires EntryPointGlobalIdxPair<std::ranges::range_value_t<View>, data_type>
        constexpr auto set_globals(View view) -> auto&&
        {
            std::ranges::copy(view | std::views::take(NGlobals), globals_.begin());
            return *this;
        }

        /**
         * @brief Set local derivative values from a view.
         *
         * The view must reference a value of DataType.  The size of the input view is assumed to be larger or equal
         * to
         * @ref NLocals_DY_Entrypoint "NLocals".
         *
         * @tparam View Types of the view.
         * @param view View object.
         * @return Universal reference to the caller.
         */
        template <typename View>
            requires internal::ValueErrorConvertible<std::ranges::range_value_t<View>, data_type>
        constexpr auto set_locals(View view) -> auto&&
        {
            std::ranges::copy(view | std::views::take(NLocals), locals_.begin());
            return *this;
        }

        /**
         * @}
         */

      private:
        friend EntryPointBase;
        LocalDerivs locals_{};   //!< Local derivatives.
        GlobalDerivs globals_{}; //!< Global label and derivatives pair. The label is using **0-based indexing**.

        template <internal::ValueErrorConvertible<data_type>... DataTypes>
        constexpr void set_locals_imp(DataTypes... locals)
        {
            locals_ = std::array{ ValueError<data_type>(locals)... };
        }

        template <EntryPointGlobalIdxPair<data_type>... DataTypes>
        constexpr void set_globals_imp(DataTypes... globals)
        {
            globals_ = std::array{ std::pair{ static_cast<uint32_t>(globals.first),
                                              ValueError<data_type>(globals.second) }... };
        }

        constexpr void reset_derivs()
        {
            locals_ = std::array<ValueError<data_type>, NLocals>{};
            globals_ = std::array<std::pair<uint32_t, ValueError<data_type>>, NGlobals>{};
        }
    };
}; // namespace centipede

/**
 * @brief Formatter for the class EntryPoint
 */
template <std::size_t NLocals, std::size_t NGlobals>
// NOLINTNEXTLINE (bugprone-std-namespace-modification)
struct std::formatter<centipede::EntryPoint<NLocals, NGlobals>>
{
    using data_type = centipede::EntryPoint<NLocals, NGlobals>::data_type;

    constexpr auto parse(std::format_parse_context& ctx) { return value_error_parse_option.parse(ctx); }

    auto format(const centipede::EntryPoint<NLocals, NGlobals>& entry, std::format_context& ctx) const
    {
        return std::format_to(
            ctx.out(),
            "local derivatives: [{:s}], global derivatives: [{:s}], measurement: {}",
            entry.get_locals() |
                std::views::transform(
                    [this](const auto& val_err) -> auto
                    {
                        return std::format("{}",
                                           centipede::internal::FormatHelper{ val_err, value_error_parse_option });
                    }) |
                std::views::join_with(std::string_view{ ", " }),
            entry.get_globals() |
                std::views::transform(
                    [this](const auto& idx_val_err) -> auto
                    {
                        const auto& [idx, val_err] = idx_val_err;
                        return std::format(
                            "{{{}: {}}}", idx, centipede::internal::FormatHelper{ val_err, value_error_parse_option });
                    }) |
                std::views::join_with(std::string_view{ ", " }),
            centipede::internal::FormatHelper{ entry.get_measurement(), value_error_parse_option });
    }

  private:
    std::formatter<centipede::ValueError<data_type>> value_error_parse_option;
};

/**
 * @brief Formatter for a vector of EntryPoint
 */
template <std::size_t NLocals, std::size_t NGlobals>
// NOLINTNEXTLINE (bugprone-std-namespace-modification)
struct std::formatter<std::vector<centipede::EntryPoint<NLocals, NGlobals>>>
{
    constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }

    auto format(const std::vector<centipede::EntryPoint<NLocals, NGlobals>>& entries, std::format_context& ctx) const
    {
        return std::format_to(
            ctx.out(),
            "[{:s}]",
            entries | std::views::transform([](const auto& point) -> std::string { return std::format("{}", point); }) |
                std::views::join_with(std::string{ ", " }));
    }
};
