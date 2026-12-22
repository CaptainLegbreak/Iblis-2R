// bgs::protocol::account::v1::GameAccountState::~GameAccountState, as protoc wrote it in account_types.pb.cc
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
static GameAccountState* GameAccountState_default_instance_;   // 0x0000000141E0F930
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::account::v1::GameAccountState::SharedDtor() {
  if (this != GameAccountState_default_instance_) {
    delete game_level_info_;
    delete game_time_info_;
    delete game_status_;
    delete raf_info_;
  }
}

IBLIS_DTOR bgs::protocol::account::v1::GameAccountState::~GameAccountState() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.GameAccountState)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::account::v1::GameAccountState::GameAccountState() {}

// 0x0000000141187E40 thunk vdtor:bgs::protocol::account::v1::GameAccountState
