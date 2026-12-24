#pragma once

#include "centipede/util/common_definitions.hpp"
#include <capnp/common.h>
#include <capnp/message.h>
#include <capnp/serialize-packed.h>
#include <cstddef>
#include <fstream>
#include <kj/common.h>
#include <kj/io.h>
#include <vector>

namespace centipede::internal
{
    /**
     * @brief Message reader using capnproto.
     */
    class ProtoMessageReader
    {
      public:
        explicit ProtoMessageReader(std::ifstream::native_handle_type file_desc)
            : input_stream_{ file_desc }
            , input_buffer_{ input_stream_ }
            , scratch_(scratch_size_)
        {
        }

        [[nodiscard]] auto is_done() -> bool { return input_buffer_.tryGetReadBuffer().size() == 0UZ; }

        [[nodiscard]] auto get_new_entry_reader() -> auto
        {
            // TODO: better resize it to be a multiple of a cache line.
            if (scratch_size_ > scratch_.size())
            {
                scratch_ = std::vector<capnp::word>(2 * scratch_size_);
            }
            return capnp::PackedMessageReader{
                input_buffer_,
                capnp::ReaderOptions{},
                kj::arrayPtr(scratch_.data(), scratch_.size()),
            };
        }

        void set_scratch_size(std::size_t scratch_size)
        {
            scratch_size_ = (scratch_size_ > scratch_.size()) ? scratch_size_ : scratch_size;
        }

      private:
        std::size_t scratch_size_ = common::initial_proto_reader_buffer_size;
        kj::FdInputStream input_stream_;
        kj::BufferedInputStreamWrapper input_buffer_;
        std::vector<capnp::word> scratch_;
    };
} // namespace centipede::internal
