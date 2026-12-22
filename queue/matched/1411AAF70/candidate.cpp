// bgs::protocol::channel::v2::ChannelInvitation::IsInitialized, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411AAF70
bool bgs::protocol::channel::v2::ChannelInvitation::IsInitialized() const {

  if (has_inviter()) {
    if (!this->inviter().IsInitialized()) return false;
  }
  if (has_invitee()) {
    if (!this->invitee().IsInitialized()) return false;
  }
  if (has_channel()) {
    if (!this->channel().IsInitialized()) return false;
  }
  return true;
}
