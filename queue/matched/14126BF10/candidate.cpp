// bgs::protocol::ErrorInfo::New, as protoc wrote it in rpc_types.pb.cc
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

IBLIS_SHCTOR void bgs::protocol::ErrorInfo::SharedCtor() {
  _cached_size_ = 0;
  object_address_ = NULL;
  status_ = 0u;
  service_hash_ = 0u;
  method_id_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::ErrorInfo::ErrorInfo()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.ErrorInfo)
}

IBLIS_SHDTOR void bgs::protocol::ErrorInfo::SharedDtor() {
  if (this != ErrorInfo_default_instance_) {
    delete object_address_;
  }
}

IBLIS_DTOR bgs::protocol::ErrorInfo::~ErrorInfo() {
  // @@protoc_insertion_point(destructor:bgs.protocol.ErrorInfo)
  SharedDtor();
}

// 0x000000014126BF10
bgs::protocol::ErrorInfo* bgs::protocol::ErrorInfo::New() const {
  return new ErrorInfo;
}
