// bgs::protocol::RepeatedFieldRestriction::mutable_size, as protoc wrote it in field_options.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_RepeatedFieldRestriction_size
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "bgs/low/pb/client/global_extensions/range.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::UnsignedIntRange::SharedCtor() {
  _cached_size_ = 0;
  min_ = GOOGLE_ULONGLONG(0);
  max_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::UnsignedIntRange::UnsignedIntRange()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.UnsignedIntRange)
}

IBLIS_SHDTOR void bgs::protocol::UnsignedIntRange::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::UnsignedIntRange::~UnsignedIntRange() {
  // @@protoc_insertion_point(destructor:bgs.protocol.UnsignedIntRange)
  SharedDtor();
}

// 0x0000000141208DD0
::bgs::protocol::UnsignedIntRange* bgs::protocol::RepeatedFieldRestriction::mutable_size() {
  set_has_size();
  if (size_ == NULL) size_ = new ::bgs::protocol::UnsignedIntRange;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.RepeatedFieldRestriction.size)
  return size_;
}
