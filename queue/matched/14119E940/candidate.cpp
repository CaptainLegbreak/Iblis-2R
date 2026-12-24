// RepeatedPtrField<bgs::protocol::presence::v1::SubscribeResult>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace presence { namespace v1 { class SubscribeResult; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::presence::v1::SubscribeResult* RepeatedPtrField< ::bgs::protocol::presence::v1::SubscribeResult>::Add();   // 0x000000014119E940
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/presence_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace presence {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SubscribeResult* SubscribeResult_default_instance_;   // 0x0000000141D20D28
}  // namespace v1
}  // namespace presence
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::presence::v1::SubscribeResult::SharedCtor() {
  _cached_size_ = 0;
  entity_id_ = NULL;
  result_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::presence::v1::SubscribeResult::SubscribeResult()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.presence.v1.SubscribeResult)
}

IBLIS_SHDTOR void bgs::protocol::presence::v1::SubscribeResult::SharedDtor() {
  if (this != SubscribeResult_default_instance_) {
    delete entity_id_;
  }
}

IBLIS_DTOR bgs::protocol::presence::v1::SubscribeResult::~SubscribeResult() {
  // @@protoc_insertion_point(destructor:bgs.protocol.presence.v1.SubscribeResult)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x000000014119E940
template <> ::bgs::protocol::presence::v1::SubscribeResult* RepeatedPtrField< ::bgs::protocol::presence::v1::SubscribeResult>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
