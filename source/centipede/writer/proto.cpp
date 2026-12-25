#define KJ_STD_COMPAT

#include "proto.hpp"
#include "centipede/util/error_code.hpp"
#include "centipede/util/return_types.hpp"
#include "entry.capnp.h"
#include <capnp/message.h>
#include <capnp/serialize-packed.h>
#include <cstddef>
#include <cstdint>
#include <format>
#include <fstream>
#include <ios>
#include <ranges>

namespace centipede::writer
{
    Proto::Proto(Config config)
        : config_{ std::move(config) }
        , message_{ std::make_unique<capnp::MallocMessageBuilder>() }
    {
    }

    Proto::~Proto() = default;

    Proto::Proto(Proto&&) = default;

    auto Proto::operator=(Proto&&) -> Proto& = default;

    auto Proto::init() -> VoidError
    {
        output_file_.open(config_.out_filename, std::ios::out | std::ios::binary);
        if (not output_file_.is_open())
        {
            return make_error("Cannot open the file {:?}", config_.out_filename);
        }

        return {};
    }

    auto Proto::write_current_entry() -> ResultError<std::size_t>
    {
        auto entry = message_->initRoot<common::Entry>();

        auto entrypoints = entry.initEntrypoint(static_cast<uint32_t>(entrypoints_.size()));

        for (auto [entrypoint_out, entrypoint_in] : std::views::zip(std::views::all(entrypoints), entrypoints_))
        {
            // set measurement
            auto meas = entrypoint_out.initMeas();
            meas.setId(0);
            meas.setValue(entrypoint_in.get_measurement().value);
            meas.setError(entrypoint_in.get_measurement().error);

            // set local coefficients
            const auto& locals = entrypoint_in.get_locals();
            auto local_derivs = entrypoint_out.initLocalDerivs(static_cast<uint32_t>(locals.size()));
            for (auto [idx, local_out, local_in] : std::views::zip(std::views::iota(0U), local_derivs, locals))
            {
                local_out.setId(idx);
                local_out.setValue(local_in.value);
                local_out.setError(local_in.error);
            }

            // set global coefficients
            const auto& globals = entrypoint_in.get_globals();
            auto global_derivs = entrypoint_out.initGlobalDerivs(static_cast<uint32_t>(globals.size()));

            for (auto [global_out, global_in] : std::views::zip(global_derivs, globals))
            {
                const auto& [idx, global_val] = global_in;
                global_out.setId(idx);
                global_out.setValue(global_val.value);
                global_out.setError(global_val.error);
            }
        }
        capnp::writePackedMessageToFd(output_file_.native_handle(), *message_);

        entrypoints_.clear();
        return 0;
    }
} // namespace centipede::writer
