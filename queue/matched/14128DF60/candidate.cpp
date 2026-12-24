// bgs::protocol::SignedFieldRestriction::mutable_limits, as protoc wrote it in field_options.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_SignedFieldRestriction_limits
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "bgs/low/pb/client/global_extensions/range.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::SignedIntRange::SharedCtor() {
  _cached_size_ = 0;
  min_ = GOOGLE_LONGLONG(0);
  max_ = GOOGLE_LONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::SignedIntRange::SignedIntRange()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.SignedIntRange)
}

IBLIS_SHDTOR void bgs::protocol::SignedIntRange::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::SignedIntRange::~SignedIntRange() {
  // @@protoc_insertion_point(destructor:bgs.protocol.SignedIntRange)
  SharedDtor();
}

// 0x000000014128DF60
::bgs::protocol::SignedIntRange* bgs::protocol::SignedFieldRestriction::mutable_limits() {
  set_has_limits();
  if (limits_ == NULL) limits_ = new ::bgs::protocol::SignedIntRange;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.SignedFieldRestriction.limits)
  return limits_;
}
