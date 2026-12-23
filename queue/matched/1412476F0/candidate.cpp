// bgs::protocol::friends::v2::client::SentInvitationAddedNotification::SerializeWithCachedSizesToArray, as protoc wrote it in friends_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt64
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v2/friends_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::friends::v2::client::SentInvitation>(int field_number_arg, const ::bgs::protocol::friends::v2::client::SentInvitation& value, uint8* target);   // 0x0000000141243830

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001412476F0
::google::protobuf::uint8* bgs::protocol::friends::v2::client::SentInvitationAddedNotification::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.friends.v2.client.SentInvitationAddedNotification)
  // optional uint64 agent_account_id = 1;
  if (has_agent_account_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(1, this->agent_account_id(), target);
  }

  // repeated .bgs.protocol.friends.v2.client.SentInvitation invitations = 2;
  for (int i = 0; i < this->invitations_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->invitations(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.friends.v2.client.SentInvitationAddedNotification)
  return target;
}
