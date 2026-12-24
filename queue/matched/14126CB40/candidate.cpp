// bgs::protocol::FanoutTarget::New, as protoc wrote it in rpc_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/rpc_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static FanoutTarget* FanoutTarget_default_instance_;   // 0x0000000141E10258
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::FanoutTarget::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  client_id_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  key_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  object_id_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::FanoutTarget::FanoutTarget()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.FanoutTarget)
}

IBLIS_SHDTOR void bgs::protocol::FanoutTarget::SharedDtor() {
  if (client_id_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete client_id_;
  }
  if (key_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete key_;
  }
  if (this != FanoutTarget_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::FanoutTarget::~FanoutTarget() {
  // @@protoc_insertion_point(destructor:bgs.protocol.FanoutTarget)
  SharedDtor();
}

// 0x000000014126CB40
bgs::protocol::FanoutTarget* bgs::protocol::FanoutTarget::New() const {
  return new FanoutTarget;
}
