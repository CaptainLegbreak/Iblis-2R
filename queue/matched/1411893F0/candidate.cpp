// bgs::protocol::account::v1::GameAccountStateTagged::IsInitialized, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411893F0
bool bgs::protocol::account::v1::GameAccountStateTagged::IsInitialized() const {

  if (has_game_account_state()) {
    if (!this->game_account_state().IsInitialized()) return false;
  }
  return true;
}
