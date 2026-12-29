target_sources(
    core
    PRIVATE binary.cpp proto.cpp
    PUBLIC FILE_SET publicHeaders TYPE HEADERS FILES binary.hpp proto.hpp base.hpp
    PRIVATE FILE_SET privateHeaders TYPE HEADERS FILES proto_message_reader.hpp
)
