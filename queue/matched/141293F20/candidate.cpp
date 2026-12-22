// bgs::protocol::EntityIdRestriction::New, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::EntityIdRestriction::SharedCtor() {
  _cached_size_ = 0;
  needed_ = false;
  kind_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::EntityIdRestriction::EntityIdRestriction()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.EntityIdRestriction)
}

IBLIS_SHDTOR void bgs::protocol::EntityIdRestriction::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::EntityIdRestriction::~EntityIdRestriction() {
  // @@protoc_insertion_point(destructor:bgs.protocol.EntityIdRestriction)
  SharedDtor();
}

// 0x0000000141293F20
bgs::protocol::EntityIdRestriction* bgs::protocol::EntityIdRestriction::New() const {
  return new EntityIdRestriction;
}
