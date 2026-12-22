// bgs::protocol::account::v1::GameAccountStateNotification::New, as protoc wrote it in account_service.pb.cc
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
static GameAccountStateNotification* GameAccountStateNotification_default_instance_;   // 0x0000000141E0FEB0
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::account::v1::GameAccountStateNotification::SharedCtor() {
  _cached_size_ = 0;
  game_account_state_ = NULL;
  subscriber_id_ = GOOGLE_ULONGLONG(0);
  game_account_tags_ = NULL;
  subscription_completed_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::GameAccountStateNotification::GameAccountStateNotification()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.GameAccountStateNotification)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::GameAccountStateNotification::SharedDtor() {
  if (this != GameAccountStateNotification_default_instance_) {
    delete game_account_state_;
    delete game_account_tags_;
  }
}

IBLIS_DTOR bgs::protocol::account::v1::GameAccountStateNotification::~GameAccountStateNotification() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.GameAccountStateNotification)
  SharedDtor();
}

// 0x0000000141219570
bgs::protocol::account::v1::GameAccountStateNotification* bgs::protocol::account::v1::GameAccountStateNotification::New() const {
  return new GameAccountStateNotification;
}
