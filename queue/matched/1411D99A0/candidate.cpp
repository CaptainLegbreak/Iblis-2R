// bgs::protocol::recent_players::v1::client::AddRecentPlayersOptions::Clear, as protoc wrote it in recent_players_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/recent_players_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411D99A0
void bgs::protocol::recent_players::v1::client::AddRecentPlayersOptions::Clear() {
  program_ = 0u;
  recent_player_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
