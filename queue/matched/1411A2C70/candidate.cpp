// bgs::protocol::channel::v2::FindChannelOptions::SerializeWithCachedSizesToArray, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_KEPT_Fixed32
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v2/channel_types.ltcg.h"

// 0x00000001411A2C70
::google::protobuf::uint8* bgs::protocol::channel::v2::FindChannelOptions::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.channel.v2.FindChannelOptions)
  // optional .bgs.protocol.channel.v2.UniqueChannelType type = 1;
  if (has_type()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->type(), target);
  }

  // optional string identity = 2;
  if (has_identity()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        2, this->identity(), target);
  }

  // optional fixed32 locale = 3;
  if (has_locale()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFixed32ToArray(3, this->locale(), target);
  }

  // repeated .bgs.protocol.v2.Attribute search_attribute = 4;
  for (int i = 0; i < this->search_attribute_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        4, this->search_attribute(i), target);
  }

  // repeated .bgs.protocol.account.v1.AccountId reservation = 6;
  for (int i = 0; i < this->reservation_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        6, this->reservation(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.channel.v2.FindChannelOptions)
  return target;
}
