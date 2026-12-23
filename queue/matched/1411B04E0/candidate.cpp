// bgs::protocol::leaderboard::v1::client::GetRanksRequest::SerializeWithCachedSizesToArray, as protoc wrote it in leaderboard_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_UInt32
#include "bgs/low/pb/client/api/client/v1/leaderboard_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411B04E0
::google::protobuf::uint8* bgs::protocol::leaderboard::v1::client::GetRanksRequest::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.leaderboard.v1.client.GetRanksRequest)
  // optional string leaderboard_id = 1;
  if (has_leaderboard_id()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        1, this->leaderboard_id(), target);
  }

  // optional uint64 continuation = 2;
  if (has_continuation()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(2, this->continuation(), target);
  }

  // optional uint32 count = 3 [default = 10];
  if (has_count()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(3, this->count(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.leaderboard.v1.client.GetRanksRequest)
  return target;
}
