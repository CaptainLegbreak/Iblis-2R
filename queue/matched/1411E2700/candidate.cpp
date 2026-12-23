// bgs::protocol::channel::v2::GetChannelRequest::SerializeWithCachedSizesToArray, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Bool
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::GameAccountHandle>(int field_number_arg, const ::bgs::protocol::account::v1::GameAccountHandle& value, uint8* target);   // 0x000000014118E0E0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::channel::v2::ChannelId>(int field_number_arg, const ::bgs::protocol::channel::v2::ChannelId& value, uint8* target);   // 0x00000001411ADA60

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001411E2700
::google::protobuf::uint8* bgs::protocol::channel::v2::GetChannelRequest::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.channel.v2.GetChannelRequest)
  // optional .bgs.protocol.account.v1.GameAccountHandle agent_id = 1;
  if (has_agent_id()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->agent_id(), target);
  }

  // optional .bgs.protocol.channel.v2.ChannelId channel_id = 2;
  if (has_channel_id()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->channel_id(), target);
  }

  // optional bool fetch_attributes = 5;
  if (has_fetch_attributes()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(5, this->fetch_attributes(), target);
  }

  // optional bool fetch_members = 6;
  if (has_fetch_members()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(6, this->fetch_members(), target);
  }

  // optional bool fetch_invitations = 7;
  if (has_fetch_invitations()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(7, this->fetch_invitations(), target);
  }

  // optional bool fetch_roles = 8;
  if (has_fetch_roles()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(8, this->fetch_roles(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.channel.v2.GetChannelRequest)
  return target;
}
