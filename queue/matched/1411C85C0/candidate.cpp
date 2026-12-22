// bgs::protocol::v2::AttributeFilter::New, as protoc wrote it in attribute_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/attribute_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::v2::AttributeFilter::SharedCtor() {
  _cached_size_ = 0;
  op_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::v2::AttributeFilter::AttributeFilter()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.v2.AttributeFilter)
}

IBLIS_SHDTOR void bgs::protocol::v2::AttributeFilter::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::v2::AttributeFilter::~AttributeFilter() {
  // @@protoc_insertion_point(destructor:bgs.protocol.v2.AttributeFilter)
  SharedDtor();
}

// 0x00000001411C85C0
bgs::protocol::v2::AttributeFilter* bgs::protocol::v2::AttributeFilter::New() const {
  return new AttributeFilter;
}
