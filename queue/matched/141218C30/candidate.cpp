// bgs::protocol::account::v1::AccountStateNotification::New, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static AccountStateNotification* AccountStateNotification_default_instance_;   // 0x0000000141E0FF28
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::account::v1::AccountStateNotification::SharedCtor() {
  _cached_size_ = 0;
  account_state_ = NULL;
  subscriber_id_ = GOOGLE_ULONGLONG(0);
  account_tags_ = NULL;
  subscription_completed_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::AccountStateNotification::AccountStateNotification()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.AccountStateNotification)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::AccountStateNotification::SharedDtor() {
  if (this != AccountStateNotification_default_instance_) {
    delete account_state_;
    delete account_tags_;
  }
}

IBLIS_DTOR bgs::protocol::account::v1::AccountStateNotification::~AccountStateNotification() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.AccountStateNotification)
  SharedDtor();
}

// 0x0000000141218C30
bgs::protocol::account::v1::AccountStateNotification* bgs::protocol::account::v1::AccountStateNotification::New() const {
  return new AccountStateNotification;
}
