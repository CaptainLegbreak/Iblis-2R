// bgs::protocol::account::v1::GameAccountStateTagged::New, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static GameAccountStateTagged* GameAccountStateTagged_default_instance_;   // 0x0000000141E0F818
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::account::v1::GameAccountStateTagged::SharedCtor() {
  _cached_size_ = 0;
  game_account_state_ = NULL;
  game_account_tags_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::GameAccountStateTagged::GameAccountStateTagged()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.GameAccountStateTagged)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::GameAccountStateTagged::SharedDtor() {
  if (this != GameAccountStateTagged_default_instance_) {
    delete game_account_state_;
    delete game_account_tags_;
  }
}

IBLIS_DTOR bgs::protocol::account::v1::GameAccountStateTagged::~GameAccountStateTagged() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.GameAccountStateTagged)
  SharedDtor();
}

// 0x0000000141188DC0
bgs::protocol::account::v1::GameAccountStateTagged* bgs::protocol::account::v1::GameAccountStateTagged::New() const {
  return new GameAccountStateTagged;
}
