@0x85d6840a03e71113;

using Cxx = import "/capnp/c++.capnp";
$Cxx.namespace("centipede::common");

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
