// bgs::protocol::account::v1::AccountStateNotification::mutable_account_state, as protoc wrote it in account_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#define IBLIS_KEPT_AccountStateNotification_account_state
#include "bgs/low/pb/client/account_service.pb.h"
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static AccountState* AccountState_default_instance_;   // 0x0000000141D20710
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::account::v1::AccountState::SharedCtor() {
  _cached_size_ = 0;
  account_level_info_ = NULL;
  privacy_info_ = NULL;
  parental_control_info_ = NULL;
  security_status_ = NULL;
  government_curfew_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::AccountState::AccountState()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.AccountState)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::AccountState::SharedDtor() {
  if (this != AccountState_default_instance_) {
    delete account_level_info_;
    delete privacy_info_;
    delete parental_control_info_;
    delete security_status_;
    delete government_curfew_;
  }
}

IBLIS_DTOR bgs::protocol::account::v1::AccountState::~AccountState() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.AccountState)
  SharedDtor();
}

// 0x00000001410EC920
::bgs::protocol::account::v1::AccountState* bgs::protocol::account::v1::AccountStateNotification::mutable_account_state() {
  set_has_account_state();
  if (account_state_ == NULL) account_state_ = new ::bgs::protocol::account::v1::AccountState;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.account.v1.AccountStateNotification.account_state)
  return account_state_;
}
