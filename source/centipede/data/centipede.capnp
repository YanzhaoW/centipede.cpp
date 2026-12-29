@0x85d6840a03e71113;

using Cxx = import "/capnp/c++.capnp";
$Cxx.namespace("centipede::proto");

struct ValueError
{
    value @0 : Float32;
    error @1 : Float32;
}

struct IdxValueError
{
    id @0 : UInt32;
    value @1 : Float32;
    error @2 : Float32;
}


struct Entrypoint
{
    localDerivs @0 : List(ValueError);
    globalDerivs @1 : List(IdxValueError);
    meas @2 : ValueError;
}

struct Entry
{
    entrypoint @0 : List(Entrypoint);
}

struct ProgramVersion
{
    major @0 : UInt32;
    minor @1 : UInt32;
    patch @2 : UInt32;
}

struct MetaInfo
{
    programVersion @0 : ProgramVersion;
    numOfGlobals @1 : UInt64;
    fixedGlobalsIds @2 : List(UInt64);
}
