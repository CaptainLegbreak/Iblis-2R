// bgs::protocol::account::v1::GameAccountState::IsInitialized, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141188CB0
bool bgs::protocol::account::v1::GameAccountState::IsInitialized() const {

  if (has_game_level_info()) {
    if (!this->game_level_info().IsInitialized()) return false;
  }
  return true;
}
