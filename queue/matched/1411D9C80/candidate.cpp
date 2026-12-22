// bgs::protocol::recent_players::v1::client::AddRecentPlayersOptions::SerializeWithCachedSizes, as protoc wrote it in recent_players_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/recent_players_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411D9C80
void bgs::protocol::recent_players::v1::client::AddRecentPlayersOptions::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.recent_players.v1.client.AddRecentPlayersOptions)
  // repeated .bgs.protocol.recent_players.v1.client.RecentPlayerOptions recent_player = 2;
  for (int i = 0; i < this->recent_player_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->recent_player(i), output);
  }

  // optional fixed32 program = 3;
  if (has_program()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(3, this->program(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.recent_players.v1.client.AddRecentPlayersOptions)
}
