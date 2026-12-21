#pragma once

#include "centipede/core/config.hpp"
#include "centipede/core/engines/master_engine.hpp"
#include "centipede/core/engines/result.hpp"
#include "centipede/data/entrypoint.hpp"
#include "centipede/util/common_traits.hpp"
#include "centipede/util/error_code.hpp"
#include "centipede/util/errors.hpp"
#include "centipede/util/return_types.hpp"
#include <concepts>
#include <cstddef>
#include <memory>

namespace centipede
{

    template <typename DataType, Opt opt>
    class API;

    /**
     * @brief Factory function template to create an API object
     *
     * @tparam DataType The floating point type for the API object
     * @tparam opt Compile-time options
     * @param config Runtime configurations
     * @return An API object with an error value.
     */
    template <typename DataType = float, Opt opt = {}>
    auto create(const Config<DataType>& config = {}) -> ResultError<API<DataType, opt>>;

    /**
     * @brief Main frontend class to the library
     *
     * This class should handle all inputs and configurations from users
     */
    template <typename DataType = float, Opt opt = {}>
    class API
    {
      public:
        using MasterEngineType = core::engine::Master<DataType, opt>;
        using Conf = Config<DataType>;

        template <std::size_t NLocals, std::size_t NGlobals>
            requires(std::same_as<typename EntryPoint<NLocals, NGlobals>::data_type, DataType>)
        [[nodiscard]] auto add_entrypoint(const EntryPoint<NLocals, NGlobals>& entry_point) -> VoidError
        {
            return master_engine_->add_entrypoint(entry_point);
        }

        /**
         * @name Setters
         */
        /// @{
        /**
         * @brief Set the initial values for the global parameters with a map.
         *
         * The input argument is a map, containing the global parameter ID as the key and the initial value as the value
         * of the map.
         * @param global_init_values Initial value map.
         * @return Error value
         */
        auto set_global_init_values(const internal::MapLike auto& global_init_values)
        {
            return master_engine_->set_global_init_values(global_init_values);
        }

        /**
         * @brief Set the initial values for the global parameters with an index and a value.
         *
         * @param global_idx Global parameter index.
         * @param val Initial value.
         * @return Error value
         */
        auto set_global_init_value(std::size_t global_idx, DataType val) -> VoidError
        {
            return master_engine_->set_global_init_value(global_idx, val);
        }
        /// @}

        /**
         * @brief Analyze current filled entry.
         *
         * @return The number of entrypoints analyzed or an error.
         */
        auto analyze_current_entry() -> ResultError<std::size_t>
        {
            const auto n_points = master_engine_->get_current_state().entry.measurements.size();

            if (n_points == 0)
            {
                return make_error(Error::analysis_empty_entry);
            }

            return master_engine_->analyze().transform([n_points] -> std::size_t { return n_points; });
        };

        /**
         * @brief Calculate the parameter update from the filled entries.
         *
         * @return An error.
         */
        [[nodiscard]] auto solve() -> VoidError { return master_engine_->solve(); }

        /**
         * @brief Calculate the parameter update from the filled entries and store the information to the @p result.
         *
         * @return An error.
         */
        [[nodiscard]] auto solve(Result<DataType>& result) -> VoidError { return master_engine_->solve(result); }

        /**
         * @name Getters
         * @{
         */

        /**
         * @brief Getter for the master engine object.
         */
        [[nodiscard]] auto get_master_engine() const -> const auto& { return *master_engine_; }

        /**
         * @brief Getter for the current state of the master engine.
         */
        [[nodiscard]] auto get_current_state() const -> const auto& { return master_engine_->get_current_state(); }

        /**
         * @brief Getter for the current state of a slave engine.
         */
        [[nodiscard]] auto get_slave_entry_state() const -> const auto&
        {
            return master_engine_->get_engine().get_current_state();
        }

        /**
         * @brief Getter for a slave engine.
         */
        [[nodiscard]] auto get_slave_engine() const -> const auto& { return master_engine_->get_engine(); }

        /**
         * @brief Getter for the result of the master engine.
         */
        [[nodiscard]] auto get_result() const -> const auto& { return master_engine_->get_result(); }

        /**
         * @brief Getter for the configuration of the master engine.
         */
        [[nodiscard]] auto get_config() const -> const auto& { return master_engine_->get_config(); }

        /**
         * @}
         */

      private:
        std::unique_ptr<MasterEngineType> master_engine_;

        /**
         * @brief Constructor
         *
         * This is the default constructor
         */
        explicit API(const Conf& config = {})
            : master_engine_{ std::make_unique<MasterEngineType>(config) }
        {
        }

        static auto check_config(const Conf& config) -> VoidError
        {
            if (config.fixed_parameter_ids.size() >= config.n_globals)
            {
                return make_error("Invalid configuration: the number of global parameters ({}) should be larger than "
                                  "the number of fixed global parameters ({})",
                                  config.n_globals,
                                  config.fixed_parameter_ids.size());
            }
            return {};
        }

        friend auto create<DataType, opt>(const Config<DataType>& config) -> ResultError<API<DataType, opt>>;
    };

    template <typename DataType, Opt opt>
    auto create(const Config<DataType>& config) -> ResultError<API<DataType, opt>>
    {
        auto is_ok = API<DataType, opt>::check_config(config);
        if (not is_ok)
        {
            return make_error(is_ok);
        }
        return API<DataType, opt>{ config };
    }
} // namespace centipede
