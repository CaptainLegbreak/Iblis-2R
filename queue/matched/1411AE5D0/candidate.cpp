// RepeatedPtrField<bgs::protocol::account::v1::AccountId>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace account { namespace v1 { class AccountId; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::account::v1::AccountId* RepeatedPtrField< ::bgs::protocol::account::v1::AccountId>::Add();   // 0x00000001411AE5D0
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::account::v1::AccountId::SharedCtor() {
  _cached_size_ = 0;
  id_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::AccountId::AccountId()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.AccountId)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::AccountId::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::account::v1::AccountId::~AccountId() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.AccountId)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x00000001411AE5D0
template <> ::bgs::protocol::account::v1::AccountId* RepeatedPtrField< ::bgs::protocol::account::v1::AccountId>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
