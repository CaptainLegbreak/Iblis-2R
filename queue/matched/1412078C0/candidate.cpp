// bgs::protocol::leaderboard::v1::client::Rank::SerializeWithCachedSizes, as protoc wrote it in leaderboard_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/leaderboard_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412078C0
void bgs::protocol::leaderboard::v1::client::Rank::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.leaderboard.v1.client.Rank)
  // optional .bgs.protocol.account.v2.Identity user = 1;
  if (has_user()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->user(), output);
  }

  // optional string leaderboard_id = 2;
  if (has_leaderboard_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->leaderboard_id(), output);
  }

  // optional string entity_id = 3;
  if (has_entity_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->entity_id(), output);
  }

  // optional string battle_tag = 4;
  if (has_battle_tag()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      4, this->battle_tag(), output);
  }

  // optional uint64 creation_time_ms = 5;
  if (has_creation_time_ms()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(5, this->creation_time_ms(), output);
  }

  // optional uint64 position = 6;
  if (has_position()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(6, this->position(), output);
  }

  // optional .bgs.protocol.leaderboard.v1.client.Score score = 7;
  if (has_score()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      7, this->score(), output);
  }

  // optional bytes payload = 8;
  if (has_payload()) {
    ::google::protobuf::internal::WireFormatLite::WriteBytesMaybeAliased(
      8, this->payload(), output);
  }

  // optional uint64 version = 9;
  if (has_version()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(9, this->version(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.leaderboard.v1.client.Rank)
}
