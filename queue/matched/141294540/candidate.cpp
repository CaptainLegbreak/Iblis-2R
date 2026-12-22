// bgs::protocol::MessageFieldRestriction::New, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::MessageFieldRestriction::SharedCtor() {
  _cached_size_ = 0;
  needed_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::MessageFieldRestriction::MessageFieldRestriction()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.MessageFieldRestriction)
}

IBLIS_SHDTOR void bgs::protocol::MessageFieldRestriction::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::MessageFieldRestriction::~MessageFieldRestriction() {
  // @@protoc_insertion_point(destructor:bgs.protocol.MessageFieldRestriction)
  SharedDtor();
}

// 0x0000000141294540
bgs::protocol::MessageFieldRestriction* bgs::protocol::MessageFieldRestriction::New() const {
  return new MessageFieldRestriction;
}
