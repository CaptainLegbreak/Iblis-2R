// bgs::protocol::channel::v1::ChannelDescription::Clear, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141299D20
void bgs::protocol::channel::v1::ChannelDescription::Clear() {
  if (_has_bits_[0 / 32] & 7) {
    if (has_channel_id()) {
      if (channel_id_ != NULL) channel_id_->::bgs::protocol::EntityId::Clear();
    }
    current_members_ = 0u;
    if (has_state()) {
      if (state_ != NULL) state_->::bgs::protocol::channel::v1::ChannelState::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
