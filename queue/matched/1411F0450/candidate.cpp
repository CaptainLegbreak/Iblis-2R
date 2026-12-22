// bgs::protocol::channel::v2::MemberAddedNotification::IsInitialized, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411F0450
bool bgs::protocol::channel::v2::MemberAddedNotification::IsInitialized() const {

  if (has_agent_id()) {
    if (!this->agent_id().IsInitialized()) return false;
  }
  if (has_subscriber_id()) {
    if (!this->subscriber_id().IsInitialized()) return false;
  }
  if (has_channel_id()) {
    if (!this->channel_id().IsInitialized()) return false;
  }
  if (has_member()) {
    if (!this->member().IsInitialized()) return false;
  }
  return true;
}
