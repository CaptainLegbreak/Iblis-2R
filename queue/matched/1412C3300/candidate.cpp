// bgs::protocol::UnsignedIntRange::New, as protoc wrote it in range.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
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

// 0x00000001412C3300
bgs::protocol::UnsignedIntRange* bgs::protocol::UnsignedIntRange::New() const {
  return new UnsignedIntRange;
}
