// RepeatedPtrField<bgs::protocol::presence::v1::Field>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace presence { namespace v1 { class Field; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::presence::v1::Field* RepeatedPtrField< ::bgs::protocol::presence::v1::Field>::Add();   // 0x000000014119E890
}  // namespace protobuf
}  // namespace google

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

namespace google {
namespace protobuf {

// 0x000000014119E890
template <> ::bgs::protocol::presence::v1::Field* RepeatedPtrField< ::bgs::protocol::presence::v1::Field>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
