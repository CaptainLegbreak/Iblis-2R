// bgs::protocol::NO_RESPONSE::~NO_RESPONSE, as protoc wrote it in rpc_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/rpc_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::NO_RESPONSE::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::NO_RESPONSE::~NO_RESPONSE() {
  // @@protoc_insertion_point(destructor:bgs.protocol.NO_RESPONSE)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::NO_RESPONSE::NO_RESPONSE() {}

// 0x000000014126A860 thunk vdtor:bgs::protocol::NO_RESPONSE
