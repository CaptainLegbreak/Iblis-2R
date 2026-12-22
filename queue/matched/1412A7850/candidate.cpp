// bgs::protocol::VoiceCredentials::SerializeWithCachedSizes, as protoc wrote it in voice_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/voice_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412A7850
void bgs::protocol::VoiceCredentials::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.VoiceCredentials)
  // optional string voice_id = 1;
  if (has_voice_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->voice_id(), output);
  }

  // optional string token = 2;
  if (has_token()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->token(), output);
  }

  // optional string url = 3;
  if (has_url()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->url(), output);
  }

  // optional .bgs.protocol.VoiceJoinType join_type = 4;
  if (has_join_type()) {
    ::google::protobuf::internal::WireFormatLite::WriteEnum(
      4, this->join_type(), output);
  }

  // optional .bgs.protocol.VoiceMuteReason mute_reason = 5;
  if (has_mute_reason()) {
    ::google::protobuf::internal::WireFormatLite::WriteEnum(
      5, this->mute_reason(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.VoiceCredentials)
}
