// bgs::protocol::Variant::mutable_entity_id_value, as protoc wrote it in attribute_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_Variant_entity_id_value
#include "bgs/low/pb/client/attribute_types.pb.h"
#include "bgs/low/pb/client/entity_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::EntityId::SharedCtor() {
  _cached_size_ = 0;
  high_ = GOOGLE_ULONGLONG(0);
  low_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::EntityId::EntityId()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.EntityId)
}

IBLIS_SHDTOR void bgs::protocol::EntityId::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::EntityId::~EntityId() {
  // @@protoc_insertion_point(destructor:bgs.protocol.EntityId)
  SharedDtor();
}

// 0x00000001410C0B40
::bgs::protocol::EntityId* bgs::protocol::Variant::mutable_entity_id_value() {
  set_has_entity_id_value();
  if (entity_id_value_ == NULL) entity_id_value_ = new ::bgs::protocol::EntityId;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.Variant.entity_id_value)
  return entity_id_value_;
}
