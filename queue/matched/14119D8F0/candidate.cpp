// bgs::protocol::channel::v2::UniqueChannelType::SerializeWithCachedSizesToArray, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Fixed32
#define IBLIS_KEPT_String
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014119D8F0
::google::protobuf::uint8* bgs::protocol::channel::v2::UniqueChannelType::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.channel.v2.UniqueChannelType)
  // optional fixed32 program = 2;
  if (has_program()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFixed32ToArray(2, this->program(), target);
  }

  // optional string channel_type = 3;
  if (has_channel_type()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        3, this->channel_type(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.channel.v2.UniqueChannelType)
  return target;
}
