// RepeatedPtrField<bgs::protocol::presence::v1::FieldKey>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace presence { namespace v1 { class FieldKey; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::presence::v1::FieldKey* RepeatedPtrField< ::bgs::protocol::presence::v1::FieldKey>::Add();   // 0x000000014106A040
}  // namespace protobuf
}  // namespace google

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

namespace google {
namespace protobuf {

// 0x000000014106A040
template <> ::bgs::protocol::presence::v1::FieldKey* RepeatedPtrField< ::bgs::protocol::presence::v1::FieldKey>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
