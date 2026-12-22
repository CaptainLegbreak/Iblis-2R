// bgs::protocol::recent_players::v1::client::AddRecentPlayersRequest::SerializeWithCachedSizesToArray, as protoc wrote it in recent_players_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v1/recent_players_service.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v1/recent_players_service.ltcg.h"

// 0x0000000141260D70
::google::protobuf::uint8* bgs::protocol::recent_players::v1::client::AddRecentPlayersRequest::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.recent_players.v1.client.AddRecentPlayersRequest)
  // optional .bgs.protocol.recent_players.v1.client.AddRecentPlayersOptions options = 2;
  if (has_options()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->options(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.recent_players.v1.client.AddRecentPlayersRequest)
  return target;
}
