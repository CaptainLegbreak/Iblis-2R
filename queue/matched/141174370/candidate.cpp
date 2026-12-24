// bgs::protocol::channel::v2::membership::ReceivedInvitationAddedNotification::mutable_invitation, as protoc wrote it in channel_membership_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_KEPT_ReceivedInvitationAddedNotification_invitation
#include "bgs/low/pb/client/api/client/v2/channel_membership_service.pb.h"
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::channel::v2::ChannelInvitation::SharedCtor() {
  _cached_size_ = 0;
  id_ = GOOGLE_ULONGLONG(0);
  inviter_ = NULL;
  invitee_ = NULL;
  channel_ = NULL;
  slot_ = NULL;
  creation_time_ = GOOGLE_ULONGLONG(0);
  expiration_time_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::ChannelInvitation::ChannelInvitation()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.ChannelInvitation)
}

// 0x0000000141174370
::bgs::protocol::channel::v2::ChannelInvitation* bgs::protocol::channel::v2::membership::ReceivedInvitationAddedNotification::mutable_invitation() {
  set_has_invitation();
  if (invitation_ == NULL) invitation_ = new ::bgs::protocol::channel::v2::ChannelInvitation;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.v2.membership.ReceivedInvitationAddedNotification.invitation)
  return invitation_;
}
