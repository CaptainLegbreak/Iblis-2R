// bgs::protocol::account::v1::GetAccountInfoResponse::mutable_account_info, as protoc wrote it in account_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_GetAccountInfoResponse_account_info
#include "bgs/low/pb/client/account_service.pb.h"
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static AccountInfo* AccountInfo_default_instance_;   // 0x0000000141D20600
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::account::v1::AccountInfo::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  battle_tag_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  email_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  phone_number_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  full_name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  birthdate_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  country_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  default_currency_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  preferred_region_ = 0u;
  ratings_board_minimum_age_ = 0u;
  has_parental_control_ = false;
  is_email_verified_ = false;
  is_sms_protected_ = false;
  is_headless_account_ = false;
  is_employee_ = false;
  is_test_account_ = false;
  privacy_setting_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::AccountInfo::AccountInfo()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.AccountInfo)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::AccountInfo::SharedDtor() {
  if (battle_tag_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete battle_tag_;
  }
  if (email_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete email_;
  }
  if (phone_number_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete phone_number_;
  }
  if (full_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete full_name_;
  }
  if (birthdate_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete birthdate_;
  }
  if (country_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete country_;
  }
  if (default_currency_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete default_currency_;
  }
  if (this != AccountInfo_default_instance_) {
    delete privacy_setting_;
  }
}

IBLIS_DTOR bgs::protocol::account::v1::AccountInfo::~AccountInfo() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.AccountInfo)
  SharedDtor();
}

// 0x0000000141186A20
::bgs::protocol::account::v1::AccountInfo* bgs::protocol::account::v1::GetAccountInfoResponse::mutable_account_info() {
  set_has_account_info();
  if (account_info_ == NULL) account_info_ = new ::bgs::protocol::account::v1::AccountInfo;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.account.v1.GetAccountInfoResponse.account_info)
  return account_info_;
}
