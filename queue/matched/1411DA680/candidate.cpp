// bgs::protocol::recent_players::v1::client::RecentPlayerOptions::SerializeWithCachedSizes, as protoc wrote it in recent_players_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/recent_players_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411DA680
void bgs::protocol::recent_players::v1::client::RecentPlayerOptions::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.recent_players.v1.client.RecentPlayerOptions)
  // optional uint64 account_id = 1;
  if (has_account_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(1, this->account_id(), output);
  }

  // repeated .bgs.protocol.v2.Attribute attribute = 5;
  for (int i = 0; i < this->attribute_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      5, this->attribute(i), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.recent_players.v1.client.RecentPlayerOptions)
}
