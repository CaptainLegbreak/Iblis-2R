// bgs::protocol::ObjectAddress::~ObjectAddress, as protoc wrote it in rpc_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/rpc_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ObjectAddress* ObjectAddress_default_instance_;   // 0x0000000141E10268
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::ObjectAddress::SharedDtor() {
  if (this != ObjectAddress_default_instance_) {
    delete host_;
  }
}

IBLIS_DTOR bgs::protocol::ObjectAddress::~ObjectAddress() {
  // @@protoc_insertion_point(destructor:bgs.protocol.ObjectAddress)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::ObjectAddress::ObjectAddress() {}

// 0x000000014126B440 thunk vdtor:bgs::protocol::ObjectAddress
