#include "proto.hpp"
#include "centipede.capnp.h"
#include "centipede/data/ValueError.hpp"
#include "centipede/reader/base.hpp"
#include "centipede/util/error_code.hpp"
#include "centipede/util/errors.hpp"
#include "centipede/util/return_types.hpp"
#include "proto_message_reader.hpp"
#include <algorithm>
#include <capnp/common.h>
#include <capnp/serialize-packed.h>
#include <cstddef>
#include <format>
#include <iterator>
#include <kj/common.h>
#include <kj/exception.h>
#include <memory>
#include <ranges>
#include <utility>

namespace centipede::reader
{
    Proto::Proto(Config config)
        : Base{ config.in_filename }
        , config_{ std::move(config) }
    {
    }

    Proto::~Proto() = default;

    Proto::Proto(Proto&&) noexcept = default;
    auto Proto::operator=(Proto&&) noexcept -> Proto& = default;

    auto Proto::init_imp() -> VoidError
    {
        message_reader_ = std::make_unique<internal::ProtoMessageReader>(get_file_handle().native_handle());

        return read_meta_info();
    }

    auto Proto::read_meta_info() -> VoidError
    {
        auto reader = message_reader_->get_new_entry_reader();
        const auto meta_info = reader.getRoot<proto::MetaInfo>();

        auto error_code = make_error(Error::success);
        const auto is_ok = kj::runCatchingExceptions(
            [this, &meta_info, &error_code] -> void
            {
                input_data_version_str_ = std::format("{}.{}.{}",
                                                      meta_info.getProgramVersion().getMajor(),
                                                      meta_info.getProgramVersion().getMinor(),
                                                      meta_info.getProgramVersion().getPatch());

                if (meta_info.getProgramVersion().getMajor() != CENTIPEDE_VERSION_MAJOR)
                {
                    error_code = make_error(
                        Error::major_version_mismatch,
                        "The major versin used by this program ({}.{}.{}) is different than the major version used to "
                        "generate the data file ({}).",
                        CENTIPEDE_VERSION_MAJOR,
                        CENTIPEDE_VERSION_MINOR,
                        CENTIPEDE_VERSION_PATCH,
                        input_data_version_str_);
                }

                num_of_globals_ = meta_info.getNumOfGlobals();
                std::ranges::copy(meta_info.getFixedGlobalsIds(), std::back_inserter(fixed_global_ids_));
            });

        KJ_IF_MAYBE (error, is_ok)
        {
            return make_error(Error::invalid_proto_data,
                              "Error occurred when unpacking proto data from the input file. Cause of error: {}",
                              error->getDescription().cStr());
        }

        if (error_code.error() != Error::success)
        {
            return error_code;
        }

        return {};
    }

    auto Proto::is_end_of_file() const -> bool { return message_reader_->is_done(); }

    auto Proto::read_one_entry() -> ResultError<std::size_t>
    {
        auto reader = message_reader_->get_new_entry_reader();

        const auto entry = reader.getRoot<proto::Entry>();
        const auto in_entrypoints = entry.getEntrypoint();

        const auto read_size_in_words = reader.sizeInWords();
        message_reader_->set_scratch_size(read_size_in_words);

        current_n_points_ = in_entrypoints.size();

        if (entrypoints_.size() < current_n_points_)
        {
            entrypoints_.resize(current_n_points_);
        }

        for (auto [entrypoint_in, entrypoint] :
             std::views::zip(std::views::all(in_entrypoints), entrypoints_ | std::views::take(current_n_points_)))
        {
            entrypoint.reset();

            const auto meas = entrypoint_in.getMeas();
            entrypoint.set_measurement(ValueError<DataType>{ meas.getValue(), meas.getError() });

            const auto local_coefficients = entrypoint_in.getLocalDerivs();
            entrypoint.set_locals(
                local_coefficients |
                std::views::transform([](auto local) -> auto
                                      { return ValueError<DataType>{ local.getValue(), local.getError() }; }));

            const auto global_coefficients = entrypoint_in.getGlobalDerivs();
            entrypoint.set_globals(global_coefficients |
                                   std::views::transform(
                                       [](auto global) -> auto
                                       {
                                           return std::pair{
                                               global.getId(),
                                               ValueError<DataType>{ global.getValue(), global.getError() },
                                           };
                                       }));
        }
        return read_size_in_words * sizeof(capnp::word);
    }

} // namespace centipede::reader
