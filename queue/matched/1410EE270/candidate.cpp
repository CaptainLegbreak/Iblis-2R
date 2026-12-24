// RepeatedPtrField<bgs::protocol::presence::v1::FieldOperation>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace presence { namespace v1 { class FieldOperation; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::presence::v1::FieldOperation* RepeatedPtrField< ::bgs::protocol::presence::v1::FieldOperation>::Add();   // 0x00000001410EE270
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/presence_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace presence {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static FieldOperation* FieldOperation_default_instance_;   // 0x0000000141E0F948
}  // namespace v1
}  // namespace presence
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::presence::v1::FieldOperation::SharedCtor() {
  _cached_size_ = 0;
  field_ = NULL;
  operation_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::presence::v1::FieldOperation::FieldOperation()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.presence.v1.FieldOperation)
}

IBLIS_SHDTOR void bgs::protocol::presence::v1::FieldOperation::SharedDtor() {
  if (this != FieldOperation_default_instance_) {
    delete field_;
  }
}

IBLIS_DTOR bgs::protocol::presence::v1::FieldOperation::~FieldOperation() {
  // @@protoc_insertion_point(destructor:bgs.protocol.presence.v1.FieldOperation)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x00000001410EE270
template <> ::bgs::protocol::presence::v1::FieldOperation* RepeatedPtrField< ::bgs::protocol::presence::v1::FieldOperation>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
