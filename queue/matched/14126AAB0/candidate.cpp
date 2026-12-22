// bgs::protocol::Address::~Address, as protoc wrote it in rpc_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/rpc_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Address* Address_default_instance_;   // 0x0000000141E10250
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::Address::SharedDtor() {
  if (address_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete address_;
  }
  if (this != Address_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::Address::~Address() {
  // @@protoc_insertion_point(destructor:bgs.protocol.Address)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::Address::Address() {}

// 0x000000014126AAB0 thunk vdtor:bgs::protocol::Address
