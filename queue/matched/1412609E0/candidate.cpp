// bgs::protocol::recent_players::v1::client::AddRecentPlayersRequest::Clear, as protoc wrote it in recent_players_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/recent_players_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// recent_players_types.pb.cc, inlined here by link-time code generation
__forceinline void bgs::protocol::recent_players::v1::client::AddRecentPlayersOptions::Clear() {
  program_ = 0u;
  recent_player_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x00000001412609E0
void bgs::protocol::recent_players::v1::client::AddRecentPlayersRequest::Clear() {
  if (has_options()) {
    if (options_ != NULL) options_->::bgs::protocol::recent_players::v1::client::AddRecentPlayersOptions::Clear();
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
