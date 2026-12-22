// bgs::protocol::channel::v2::server::MemberRoleChangedNotification::SerializeWithCachedSizesToArray, as protoc wrote it in channel_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/server/v2/channel_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/server/v2/channel_listener.ltcg.h"

// 0x0000000141266340
::google::protobuf::uint8* bgs::protocol::channel::v2::server::MemberRoleChangedNotification::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.channel.v2.server.MemberRoleChangedNotification)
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

  // repeated .bgs.protocol.channel.v2.RoleAssignment assignment = 5;
  for (int i = 0; i < this->assignment_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        5, this->assignment(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.channel.v2.server.MemberRoleChangedNotification)
  return target;
}
