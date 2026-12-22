// bgs::protocol::FloatRange::New, as protoc wrote it in range.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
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

// 0x00000001412C3910
bgs::protocol::FloatRange* bgs::protocol::FloatRange::New() const {
  return new FloatRange;
}
