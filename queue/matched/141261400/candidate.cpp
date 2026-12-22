// bgs::protocol::recent_players::v1::client::ClearRecentPlayersRequest::SerializeWithCachedSizes, as protoc wrote it in recent_players_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/recent_players_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141261400
void bgs::protocol::recent_players::v1::client::ClearRecentPlayersRequest::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.recent_players.v1.client.ClearRecentPlayersRequest)
  // optional .bgs.protocol.recent_players.v1.client.ClearRecentPlayersOptions options = 2;
  if (has_options()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->options(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.recent_players.v1.client.ClearRecentPlayersRequest)
}
