// bgs::protocol::leaderboard::v1::client::GetRanksRequest::SerializeWithCachedSizes, as protoc wrote it in leaderboard_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/leaderboard_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411B0430
void bgs::protocol::leaderboard::v1::client::GetRanksRequest::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.leaderboard.v1.client.GetRanksRequest)
  // optional string leaderboard_id = 1;
  if (has_leaderboard_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->leaderboard_id(), output);
  }

  // optional uint64 continuation = 2;
  if (has_continuation()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(2, this->continuation(), output);
  }

  // optional uint32 count = 3 [default = 10];
  if (has_count()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(3, this->count(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.leaderboard.v1.client.GetRanksRequest)
}
