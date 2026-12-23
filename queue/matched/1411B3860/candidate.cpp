// bgs::protocol::leaderboard::v1::client::GetRanksByEntityIdsRequest::SerializeWithCachedSizesToArray, as protoc wrote it in leaderboard_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v1/leaderboard_service.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v1/leaderboard_service.ltcg.h"

// 0x00000001411B3860
::google::protobuf::uint8* bgs::protocol::leaderboard::v1::client::GetRanksByEntityIdsRequest::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.leaderboard.v1.client.GetRanksByEntityIdsRequest)
  // optional string leaderboard_id = 1;
  if (has_leaderboard_id()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        1, this->leaderboard_id(), target);
  }

  // repeated string entity_ids = 2;
  for (int i = 0; i < this->entity_ids_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteStringToArray(2, this->entity_ids(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.leaderboard.v1.client.GetRanksByEntityIdsRequest)
  return target;
}
