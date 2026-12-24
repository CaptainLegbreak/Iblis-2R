// RepeatedPtrField<bgs::protocol::account::v1::AccountLicense>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace account { namespace v1 { class AccountLicense; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::account::v1::AccountLicense* RepeatedPtrField< ::bgs::protocol::account::v1::AccountLicense>::Add();   // 0x000000014110D470
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::account::v1::AccountLicense::SharedCtor() {
  _cached_size_ = 0;
  id_ = 0u;
  expires_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::AccountLicense::AccountLicense()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.AccountLicense)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::AccountLicense::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::account::v1::AccountLicense::~AccountLicense() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.AccountLicense)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x000000014110D470
template <> ::bgs::protocol::account::v1::AccountLicense* RepeatedPtrField< ::bgs::protocol::account::v1::AccountLicense>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
