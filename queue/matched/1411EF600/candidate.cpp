// bgs::protocol::channel::v2::GetJoinVoiceTokenResponse::SerializeWithCachedSizes, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411EF600
void bgs::protocol::channel::v2::GetJoinVoiceTokenResponse::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.channel.v2.GetJoinVoiceTokenResponse)
  // optional string channel_uri = 1;
  if (has_channel_uri()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->channel_uri(), output);
  }

  // optional .bgs.protocol.VoiceCredentials credentials = 2;
  if (has_credentials()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->credentials(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.channel.v2.GetJoinVoiceTokenResponse)
}
