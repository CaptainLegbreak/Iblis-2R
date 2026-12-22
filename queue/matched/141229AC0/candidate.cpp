// bgs::protocol::block_list::v1::client::BlockedPlayer::SerializeWithCachedSizes, as protoc wrote it in block_list_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/block_list_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141229AC0
void bgs::protocol::block_list::v1::client::BlockedPlayer::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.block_list.v1.client.BlockedPlayer)
  // optional uint64 id = 1;
  if (has_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(1, this->id(), output);
  }

  // optional string battle_tag = 2;
  if (has_battle_tag()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->battle_tag(), output);
  }

  // optional uint64 creation_time_us = 4;
  if (has_creation_time_us()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(4, this->creation_time_us(), output);
  }

  // optional uint64 modified_time_us = 5;
  if (has_modified_time_us()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(5, this->modified_time_us(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.block_list.v1.client.BlockedPlayer)
}
