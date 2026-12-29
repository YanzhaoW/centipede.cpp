#include "proto.hpp"
#include "centipede.capnp.h"
#include "centipede/util/error_code.hpp"
#include "centipede/util/return_types.hpp"
#include "centipede/writer/proto_message_writer.hpp"
#include <capnp/message.h>
#include <cstddef>
#include <cstdint>
#include <format>
#include <fstream>
#include <ios>
#include <kj/common.h>
#include <memory>
#include <ranges>
#include <utility>

namespace centipede::writer
{
    Proto::Proto(Config config)
        : config_{ std::move(config) }
        , message_writer_{ nullptr }
    {
    }

    Proto::~Proto() = default;

    Proto::Proto(Proto&&) noexcept = default;

    auto Proto::operator=(Proto&&) noexcept -> Proto& = default;

    auto Proto::init() -> VoidError
    {
        output_file_.open(config_.out_filename, std::ios::out | std::ios::binary);
        if (not output_file_.is_open())
        {
            return make_error("Cannot open the file {:?}", config_.out_filename);
        }
        message_writer_ =
            std::make_unique<internal::ProtoMessageWriter>(output_file_.native_handle(), config_.buffer_size);

        write_meta_info();

        return {};
    }

    void Proto::write_meta_info()
    {
        auto message = message_writer_->new_message();

        auto meta_info = message.initRoot<proto::MetaInfo>();

        meta_info.setNumOfGlobals(config_.num_of_globals);
        meta_info.setFixedGlobalsIds(kj::arrayPtr(config_.fixed_global_ids.data(), config_.fixed_global_ids.size()));
        auto version = meta_info.initProgramVersion();
        version.setMajor(CENTIPEDE_VERSION_MAJOR);
        version.setMinor(CENTIPEDE_VERSION_MINOR);
        version.setPatch(CENTIPEDE_VERSION_PATCH);

        message_writer_->write(message);
    }

    auto Proto::write_current_entry() -> ResultError<std::size_t>
    {
        auto message = message_writer_->new_message();
        auto entry = message.initRoot<proto::Entry>();

        auto entrypoints = entry.initEntrypoint(static_cast<uint32_t>(entrypoints_.get_data().size()));

        for (auto [entrypoint_out, entrypoint_in] :
             std::views::zip(std::views::all(entrypoints), entrypoints_.get_data()))
        {
            // set measurement
            auto meas = entrypoint_out.initMeas();
            meas.setValue(entrypoint_in.get_measurement().value);
            meas.setError(entrypoint_in.get_measurement().error);

            // set local coefficients
            const auto& locals = entrypoint_in.get_locals();
            auto local_derivs = entrypoint_out.initLocalDerivs(static_cast<uint32_t>(locals.size()));
            for (auto [local_out, local_in] : std::views::zip(local_derivs, locals))
            {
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
        message_writer_->write(message);

        reset_entrypoints();
        return 0;
    }

    void Proto::close()
    {
        message_writer_->flush();
        output_file_.close();
    };
} // namespace centipede::writer
