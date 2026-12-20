#include "centipede/util/errors.hpp"
#include <magic_enum/magic_enum.hpp>
#include <string_view>

namespace centipede
{
    auto convert_error_to_str(Error error) -> std::string_view { return magic_enum::enum_name(error); }
} // namespace centipede
