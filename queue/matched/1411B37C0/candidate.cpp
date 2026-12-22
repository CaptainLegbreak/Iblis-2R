// bgs::protocol::leaderboard::v1::client::GetRanksByEntityIdsRequest::SerializeWithCachedSizes, as protoc wrote it in leaderboard_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/leaderboard_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411B37C0
void bgs::protocol::leaderboard::v1::client::GetRanksByEntityIdsRequest::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.leaderboard.v1.client.GetRanksByEntityIdsRequest)
  // optional string leaderboard_id = 1;
  if (has_leaderboard_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->leaderboard_id(), output);
  }

  // repeated string entity_ids = 2;
  for (int i = 0; i < this->entity_ids_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteString(
      2, this->entity_ids(i), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.leaderboard.v1.client.GetRanksByEntityIdsRequest)
}
