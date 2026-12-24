// bgs::protocol::account::v1::AccountState::mutable_security_status, as protoc wrote it in account_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_AccountState_security_status
#include "bgs/low/pb/client/account_types.pb.h"
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::account::v1::SecurityStatus::SharedCtor() {
  _cached_size_ = 0;
  sms_protect_enabled_ = false;
  email_verified_ = false;
  authenticator_enabled_ = false;
  sqa_enabled_ = false;
  authenticator_required_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::SecurityStatus::SecurityStatus()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.SecurityStatus)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::SecurityStatus::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::account::v1::SecurityStatus::~SecurityStatus() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.SecurityStatus)
  SharedDtor();
}

// 0x0000000141170C80
::bgs::protocol::account::v1::SecurityStatus* bgs::protocol::account::v1::AccountState::mutable_security_status() {
  set_has_security_status();
  if (security_status_ == NULL) security_status_ = new ::bgs::protocol::account::v1::SecurityStatus;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.account.v1.AccountState.security_status)
  return security_status_;
}
