// bgs::protocol::channel::v2::membership::ReceivedInvitationAddedNotification::IsInitialized, as protoc wrote it in channel_membership_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_membership_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411FD5E0
bool bgs::protocol::channel::v2::membership::ReceivedInvitationAddedNotification::IsInitialized() const {

  if (has_agent_id()) {
    if (!this->agent_id().IsInitialized()) return false;
  }
  if (has_subscriber_id()) {
    if (!this->subscriber_id().IsInitialized()) return false;
  }
  if (has_invitation()) {
    if (!this->invitation().IsInitialized()) return false;
  }
  return true;
}
