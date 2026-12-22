// bgs::protocol::session::v1::SessionIdentifier::IsInitialized, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412A2750
bool bgs::protocol::session::v1::SessionIdentifier::IsInitialized() const {

  if (has_game_account()) {
    if (!this->game_account().IsInitialized()) return false;
  }
  return true;
}
