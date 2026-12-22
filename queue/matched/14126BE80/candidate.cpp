// bgs::protocol::ErrorInfo::~ErrorInfo, as protoc wrote it in rpc_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/rpc_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ErrorInfo* ErrorInfo_default_instance_;   // 0x0000000141E10238
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::ErrorInfo::SharedDtor() {
  if (this != ErrorInfo_default_instance_) {
    delete object_address_;
  }
}

IBLIS_DTOR bgs::protocol::ErrorInfo::~ErrorInfo() {
  // @@protoc_insertion_point(destructor:bgs.protocol.ErrorInfo)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::ErrorInfo::ErrorInfo() {}

// 0x000000014126BE80 thunk vdtor:bgs::protocol::ErrorInfo
