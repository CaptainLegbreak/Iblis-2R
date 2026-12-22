// bgs::protocol::channel::v2::ChannelDescription::IsInitialized, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411A7AA0
bool bgs::protocol::channel::v2::ChannelDescription::IsInitialized() const {

  if (has_id()) {
    if (!this->id().IsInitialized()) return false;
  }
  if (has_public_channel_state()) {
    if (!this->public_channel_state().IsInitialized()) return false;
  }
  return true;
}
