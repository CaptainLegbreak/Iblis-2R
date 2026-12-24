// RepeatedPtrField<bgs::protocol::account::v1::SubscriberReference>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace account { namespace v1 { class SubscriberReference; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::account::v1::SubscriberReference* RepeatedPtrField< ::bgs::protocol::account::v1::SubscriberReference>::Add();   // 0x000000014121B440
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SubscriberReference* SubscriberReference_default_instance_;   // 0x0000000141E0F928
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::account::v1::SubscriberReference::SharedCtor() {
  _cached_size_ = 0;
  object_id_ = GOOGLE_ULONGLONG(0);
  entity_id_ = NULL;
  account_options_ = NULL;
  account_tags_ = NULL;
  game_account_options_ = NULL;
  game_account_tags_ = NULL;
  subscriber_id_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::SubscriberReference::SubscriberReference()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.SubscriberReference)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::SubscriberReference::SharedDtor() {
  if (this != SubscriberReference_default_instance_) {
    delete entity_id_;
    delete account_options_;
    delete account_tags_;
    delete game_account_options_;
    delete game_account_tags_;
  }
}

IBLIS_DTOR bgs::protocol::account::v1::SubscriberReference::~SubscriberReference() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.SubscriberReference)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x000000014121B440
template <> ::bgs::protocol::account::v1::SubscriberReference* RepeatedPtrField< ::bgs::protocol::account::v1::SubscriberReference>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
