// bgs::protocol::channel::v2::server::MemberRemovedNotification::SerializeWithCachedSizesToArray, as protoc wrote it in channel_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt32
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/server/v2/channel_listener.pb.h"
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

// 0x0000000141264F60
::google::protobuf::uint8* bgs::protocol::channel::v2::server::MemberRemovedNotification::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.channel.v2.server.MemberRemovedNotification)
  // optional .bgs.protocol.account.v1.GameAccountHandle agent_id = 1;
  if (has_agent_id()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->agent_id(), target);
  }

  // optional .bgs.protocol.channel.v2.ChannelId channel_id = 3;
  if (has_channel_id()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        3, this->channel_id(), target);
  }

  // optional uint32 reason = 4;
  if (has_reason()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(4, this->reason(), target);
  }

  // repeated .bgs.protocol.account.v1.GameAccountHandle member_id = 5;
  for (int i = 0; i < this->member_id_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        5, this->member_id(i), target);
  }

  // repeated uint64 member_account_id = 6;
  for (int i = 0; i < this->member_account_id_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteUInt64ToArray(6, this->member_account_id(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.channel.v2.server.MemberRemovedNotification)
  return target;
}
