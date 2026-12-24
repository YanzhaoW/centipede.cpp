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
     * @brief Message writer using capnproto.
     */
    class ProtoMessageWriter
    {
      public:
        // NOLINTNEXTLINE (bugprone-easily-swappable-parameters)
        explicit ProtoMessageWriter(std::ifstream::native_handle_type file_desc, std::size_t buffer_size)
            : output_stream_{ file_desc }
            , buffer_storage_(buffer_size)
            , message_buffer_(common::writer_default_message_buffer_word_size)
            , output_buffer_{ output_stream_, kj::arrayPtr(buffer_storage_.data(), buffer_storage_.size()) }
        {
        }

        void write(capnp::MallocMessageBuilder& message) { capnp::writePackedMessage(output_buffer_, message); }
        auto flush() -> void { output_buffer_.flush(); }
        auto new_message() -> auto
        {
            return capnp::MallocMessageBuilder{ kj::arrayPtr(message_buffer_.data(), message_buffer_.size()) };
        }

      private:
        kj::FdOutputStream output_stream_;
        std::vector<capnp::byte> buffer_storage_;
        std::vector<capnp::word> message_buffer_;
        kj::BufferedOutputStreamWrapper output_buffer_;
    };
} // namespace centipede::internal
