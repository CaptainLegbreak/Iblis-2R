// bgs::protocol::channel::v2::GetJoinVoiceTokenResponse::SerializeWithCachedSizesToArray, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v2/channel_service.ltcg.h"

// 0x00000001411EF6E0
::google::protobuf::uint8* bgs::protocol::channel::v2::GetJoinVoiceTokenResponse::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.channel.v2.GetJoinVoiceTokenResponse)
  // optional string channel_uri = 1;
  if (has_channel_uri()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        1, this->channel_uri(), target);
  }

  // optional .bgs.protocol.VoiceCredentials credentials = 2;
  if (has_credentials()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->credentials(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.channel.v2.GetJoinVoiceTokenResponse)
  return target;
}
