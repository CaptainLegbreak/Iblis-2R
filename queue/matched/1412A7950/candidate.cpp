// bgs::protocol::VoiceCredentials::SerializeWithCachedSizesToArray, as protoc wrote it in voice_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/voice_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/voice_types.ltcg.h"

// 0x00000001412A7950
::google::protobuf::uint8* bgs::protocol::VoiceCredentials::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.VoiceCredentials)
  // optional string voice_id = 1;
  if (has_voice_id()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        1, this->voice_id(), target);
  }

  // optional string token = 2;
  if (has_token()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        2, this->token(), target);
  }

  // optional string url = 3;
  if (has_url()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        3, this->url(), target);
  }

  // optional .bgs.protocol.VoiceJoinType join_type = 4;
  if (has_join_type()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteEnumToArray(
      4, this->join_type(), target);
  }

  // optional .bgs.protocol.VoiceMuteReason mute_reason = 5;
  if (has_mute_reason()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteEnumToArray(
      5, this->mute_reason(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.VoiceCredentials)
  return target;
}
