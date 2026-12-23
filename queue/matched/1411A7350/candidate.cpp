// bgs::protocol::channel::v2::ChannelDescription::SerializeWithCachedSizesToArray, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::channel::v2::ChannelId>(int field_number_arg, const ::bgs::protocol::channel::v2::ChannelId& value, uint8* target);   // 0x00000001411ADA60
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::channel::v2::UniqueChannelType>(int field_number_arg, const ::bgs::protocol::channel::v2::UniqueChannelType& value, uint8* target);   // 0x00000001411AD100
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::v2::Attribute>(int field_number_arg, const ::bgs::protocol::v2::Attribute& value, uint8* target);   // 0x00000001411ACBE0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::channel::v2::PublicChannelState>(int field_number_arg, const ::bgs::protocol::channel::v2::PublicChannelState& value, uint8* target);   // 0x00000001411ADB50

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001411A7350
::google::protobuf::uint8* bgs::protocol::channel::v2::ChannelDescription::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.channel.v2.ChannelDescription)
  // optional .bgs.protocol.channel.v2.ChannelId id = 1;
  if (has_id()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->id(), target);
  }

  // optional .bgs.protocol.channel.v2.UniqueChannelType type = 2;
  if (has_type()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->type(), target);
  }

  // optional string name = 3;
  if (has_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        3, this->name(), target);
  }

  // optional .bgs.protocol.channel.v2.PrivacyLevel privacy_level = 4;
  if (has_privacy_level()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteEnumToArray(
      4, this->privacy_level(), target);
  }

  // repeated .bgs.protocol.v2.Attribute attribute = 5;
  for (int i = 0; i < this->attribute_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        5, this->attribute(i), target);
  }

  // optional uint32 member_count = 6;
  if (has_member_count()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(6, this->member_count(), target);
  }

  // optional .bgs.protocol.channel.v2.PublicChannelState public_channel_state = 110;
  if (has_public_channel_state()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        110, this->public_channel_state(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.channel.v2.ChannelDescription)
  return target;
}
