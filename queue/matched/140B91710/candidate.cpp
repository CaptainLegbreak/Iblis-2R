// bgs::protocol::presence::v1::Field::mutable_key, as protoc wrote it in presence_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_Field_key
#include "bgs/low/pb/client/presence_types.pb.h"
#include "bgs/low/pb/client/presence_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::presence::v1::FieldKey::SharedCtor() {
  _cached_size_ = 0;
  program_ = 0u;
  group_ = 0u;
  field_ = 0u;
  unique_id_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::presence::v1::FieldKey::FieldKey()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.presence.v1.FieldKey)
}

IBLIS_SHDTOR void bgs::protocol::presence::v1::FieldKey::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::presence::v1::FieldKey::~FieldKey() {
  // @@protoc_insertion_point(destructor:bgs.protocol.presence.v1.FieldKey)
  SharedDtor();
}

// 0x0000000140B91710
::bgs::protocol::presence::v1::FieldKey* bgs::protocol::presence::v1::Field::mutable_key() {
  set_has_key();
  if (key_ == NULL) key_ = new ::bgs::protocol::presence::v1::FieldKey;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.presence.v1.Field.key)
  return key_;
}
