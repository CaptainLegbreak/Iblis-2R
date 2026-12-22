// bgs::protocol::account::v2::GameAccountHandle::~GameAccountHandle, as protoc wrote it in game_account_handle.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/game_account_handle.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::account::v2::GameAccountHandle::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::account::v2::GameAccountHandle::~GameAccountHandle() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v2.GameAccountHandle)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::account::v2::GameAccountHandle::GameAccountHandle() {}

// 0x000000014127ACF0 thunk vdtor:bgs::protocol::account::v2::GameAccountHandle
