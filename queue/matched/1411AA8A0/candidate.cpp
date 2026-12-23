// bgs::protocol::channel::v2::ChannelInvitation::SerializeWithCachedSizesToArray, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Fixed64
#define IBLIS_KEPT_UInt64
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::channel::v2::MemberDescription>(int field_number_arg, const ::bgs::protocol::channel::v2::MemberDescription& value, uint8* target);   // 0x00000001411AE3A0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::channel::v2::ChannelSlot>(int field_number_arg, const ::bgs::protocol::channel::v2::ChannelSlot& value, uint8* target);   // 0x00000001411AE110

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001411AA8A0
::google::protobuf::uint8* bgs::protocol::channel::v2::ChannelInvitation::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.channel.v2.ChannelInvitation)
  // optional fixed64 id = 1;
  if (has_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFixed64ToArray(1, this->id(), target);
  }

  // optional .bgs.protocol.channel.v2.MemberDescription inviter = 2;
  if (has_inviter()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->inviter(), target);
  }

  // optional .bgs.protocol.channel.v2.MemberDescription invitee = 3;
  if (has_invitee()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        3, this->invitee(), target);
  }

  // optional .bgs.protocol.channel.v2.ChannelDescription channel = 4;
  if (has_channel()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        4, this->channel(), target);
  }

  // optional .bgs.protocol.channel.v2.ChannelSlot slot = 5;
  if (has_slot()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        5, this->slot(), target);
  }

  // optional uint64 creation_time = 7;
  if (has_creation_time()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(7, this->creation_time(), target);
  }

  // optional uint64 expiration_time = 8;
  if (has_expiration_time()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(8, this->expiration_time(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.channel.v2.ChannelInvitation)
  return target;
}
