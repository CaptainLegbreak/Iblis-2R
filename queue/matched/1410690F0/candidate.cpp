// bgs::protocol::presence::v1::FieldOperation::mutable_field, as protoc wrote it in presence_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#define IBLIS_KEPT_FieldOperation_field
#include "bgs/low/pb/client/presence_types.pb.h"
#include "bgs/low/pb/client/presence_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace presence {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Field* Field_default_instance_;   // 0x0000000141D20720
}  // namespace v1
}  // namespace presence
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::presence::v1::Field::SharedCtor() {
  _cached_size_ = 0;
  key_ = NULL;
  value_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::presence::v1::Field::Field()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.presence.v1.Field)
}

IBLIS_SHDTOR void bgs::protocol::presence::v1::Field::SharedDtor() {
  if (this != Field_default_instance_) {
    delete key_;
    delete value_;
  }
}

IBLIS_DTOR bgs::protocol::presence::v1::Field::~Field() {
  // @@protoc_insertion_point(destructor:bgs.protocol.presence.v1.Field)
  SharedDtor();
}

// 0x00000001410690F0
::bgs::protocol::presence::v1::Field* bgs::protocol::presence::v1::FieldOperation::mutable_field() {
  set_has_field();
  if (field_ == NULL) field_ = new ::bgs::protocol::presence::v1::Field;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.presence.v1.FieldOperation.field)
  return field_;
}
