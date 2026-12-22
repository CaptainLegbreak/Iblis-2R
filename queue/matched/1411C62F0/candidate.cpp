// bgs::protocol::Identity::IsInitialized, as protoc wrote it in entity_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/entity_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411C62F0
bool bgs::protocol::Identity::IsInitialized() const {

  if (has_account_id()) {
    if (!this->account_id().IsInitialized()) return false;
  }
  if (has_game_account_id()) {
    if (!this->game_account_id().IsInitialized()) return false;
  }
  return true;
}
