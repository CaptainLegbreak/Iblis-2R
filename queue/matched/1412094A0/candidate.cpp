// bgs::protocol::FloatFieldRestriction::mutable_limits, as protoc wrote it in field_options.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_FloatFieldRestriction_limits
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "bgs/low/pb/client/global_extensions/range.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::FloatRange::SharedCtor() {
  _cached_size_ = 0;
  min_ = 0;
  max_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::FloatRange::FloatRange()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.FloatRange)
}

IBLIS_SHDTOR void bgs::protocol::FloatRange::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::FloatRange::~FloatRange() {
  // @@protoc_insertion_point(destructor:bgs.protocol.FloatRange)
  SharedDtor();
}

// 0x00000001412094A0
::bgs::protocol::FloatRange* bgs::protocol::FloatFieldRestriction::mutable_limits() {
  set_has_limits();
  if (limits_ == NULL) limits_ = new ::bgs::protocol::FloatRange;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.FloatFieldRestriction.limits)
  return limits_;
}
