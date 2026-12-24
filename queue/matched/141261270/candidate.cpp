// bgs::protocol::recent_players::v1::client::ClearRecentPlayersRequest::Clear, as protoc wrote it in recent_players_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/recent_players_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// recent_players_types.pb.cc, inlined here by link-time code generation
__forceinline void bgs::protocol::recent_players::v1::client::ClearRecentPlayersOptions::Clear() {
  program_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x0000000141261270
void bgs::protocol::recent_players::v1::client::ClearRecentPlayersRequest::Clear() {
  if (has_options()) {
    if (options_ != NULL) options_->::bgs::protocol::recent_players::v1::client::ClearRecentPlayersOptions::Clear();
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
