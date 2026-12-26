target_sources(
    core
    PRIVATE proto.cpp binary.cpp
    PUBLIC FILE_SET publicHeaders TYPE HEADERS FILES proto.hpp binary.hpp
    PRIVATE FILE_SET privateHeaders TYPE HEADERS FILES proto_message_writer.hpp
)
