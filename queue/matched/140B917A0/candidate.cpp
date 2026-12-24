// bgs::protocol::presence::v1::Field::mutable_value, as protoc wrote it in presence_types.pb.h
#define IBLIS_KEPT_Field_value
#include "bgs/low/pb/client/presence_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140B917A0
::bgs::protocol::Variant* bgs::protocol::presence::v1::Field::mutable_value() {
  set_has_value();
  if (value_ == NULL) value_ = new ::bgs::protocol::Variant;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.presence.v1.Field.value)
  return value_;
}
