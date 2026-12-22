// bgs::protocol::recent_players::v1::client::RecentPlayer::SerializeWithCachedSizes, as protoc wrote it in recent_players_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/recent_players_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411DB4D0
void bgs::protocol::recent_players::v1::client::RecentPlayer::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.recent_players.v1.client.RecentPlayer)
  // optional uint64 id = 1;
  if (has_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(1, this->id(), output);
  }

  // optional fixed32 program = 2;
  if (has_program()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(2, this->program(), output);
  }

  // repeated .bgs.protocol.v2.Attribute attribute = 4;
  for (int i = 0; i < this->attribute_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->attribute(i), output);
  }

  // optional uint64 creation_time_us = 5;
  if (has_creation_time_us()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(5, this->creation_time_us(), output);
  }

  // optional uint64 modified_time_us = 6;
  if (has_modified_time_us()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(6, this->modified_time_us(), output);
  }

  // optional uint64 counter = 7;
  if (has_counter()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(7, this->counter(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.recent_players.v1.client.RecentPlayer)
}
