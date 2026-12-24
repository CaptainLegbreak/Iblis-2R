// RepeatedPtrField<bgs::protocol::account::v1::AuthorizedData>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace account { namespace v1 { class AuthorizedData; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::account::v1::AuthorizedData* RepeatedPtrField< ::bgs::protocol::account::v1::AuthorizedData>::Add();   // 0x000000014121B510
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static AuthorizedData* AuthorizedData_default_instance_;   // 0x0000000141E0F838
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::account::v1::AuthorizedData::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  data_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::AuthorizedData::AuthorizedData()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.AuthorizedData)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::AuthorizedData::SharedDtor() {
  if (data_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete data_;
  }
  if (this != AuthorizedData_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::account::v1::AuthorizedData::~AuthorizedData() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.AuthorizedData)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x000000014121B510
template <> ::bgs::protocol::account::v1::AuthorizedData* RepeatedPtrField< ::bgs::protocol::account::v1::AuthorizedData>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
