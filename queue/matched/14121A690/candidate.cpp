// bgs::protocol::account::v1::GameAccountSessionNotification::New, as protoc wrote it in account_service.pb.cc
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
static GameAccountSessionNotification* GameAccountSessionNotification_default_instance_;   // 0x0000000141E0FF38
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::account::v1::GameAccountSessionNotification::SharedCtor() {
  _cached_size_ = 0;
  game_account_ = NULL;
  session_info_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::GameAccountSessionNotification::GameAccountSessionNotification()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.GameAccountSessionNotification)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::GameAccountSessionNotification::SharedDtor() {
  if (this != GameAccountSessionNotification_default_instance_) {
    delete game_account_;
    delete session_info_;
  }
}

IBLIS_DTOR bgs::protocol::account::v1::GameAccountSessionNotification::~GameAccountSessionNotification() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.GameAccountSessionNotification)
  SharedDtor();
}

// 0x000000014121A690
bgs::protocol::account::v1::GameAccountSessionNotification* bgs::protocol::account::v1::GameAccountSessionNotification::New() const {
  return new GameAccountSessionNotification;
}
