// bgs::protocol::channel::v2::membership::ReceivedInvitationAddedNotification::Clear, as protoc wrote it in channel_membership_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_membership_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411FCEF0
void bgs::protocol::channel::v2::membership::ReceivedInvitationAddedNotification::Clear() {
  if (_has_bits_[0 / 32] & 7) {
    if (has_agent_id()) {
      if (agent_id_ != NULL) agent_id_->::bgs::protocol::account::v1::GameAccountHandle::Clear();
    }
    if (has_subscriber_id()) {
      if (subscriber_id_ != NULL) subscriber_id_->::bgs::protocol::account::v1::GameAccountHandle::Clear();
    }
    if (has_invitation()) {
      if (invitation_ != NULL) invitation_->::bgs::protocol::channel::v2::ChannelInvitation::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
