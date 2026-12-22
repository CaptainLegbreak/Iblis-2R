// bgs::protocol::Header::~Header, as protoc wrote it in rpc_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "bgs/low/pb/client/rpc_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::Header::Header() {}

// 0x000000014126D5A0 thunk vdtor:bgs::protocol::Header
