// bgs::protocol::leaderboard::v1::client::GetRanksByPositionRequest::SerializeWithCachedSizesToArray, as protoc wrote it in leaderboard_service.pb.cc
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

// 0x00000001411B1280
::google::protobuf::uint8* bgs::protocol::leaderboard::v1::client::GetRanksByPositionRequest::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.leaderboard.v1.client.GetRanksByPositionRequest)
  // optional string leaderboard_id = 1;
  if (has_leaderboard_id()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        1, this->leaderboard_id(), target);
  }

  // repeated uint64 positions = 2 [packed = true];
  if (this->positions_size() > 0) {
    target = ::google::protobuf::internal::WireFormatLite::WriteTagToArray(
      2,
      ::google::protobuf::internal::WireFormatLite::WIRETYPE_LENGTH_DELIMITED,
      target);
    target = ::google::protobuf::io::CodedOutputStream::WriteVarint32ToArray(
      _positions_cached_byte_size_, target);
  }
  for (int i = 0; i < this->positions_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteUInt64NoTagToArray(this->positions(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.leaderboard.v1.client.GetRanksByPositionRequest)
  return target;
}
