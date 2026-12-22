// bgs::protocol::channel::v2::ActiveChannelDescription::Clear, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/server/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412BCA40
void bgs::protocol::channel::v2::ActiveChannelDescription::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    if (has_type()) {
      if (type_ != NULL) type_->::bgs::protocol::channel::v2::UniqueChannelType::Clear();
    }
    if (has_channel_id()) {
      if (channel_id_ != NULL) channel_id_->::bgs::protocol::channel::v2::ChannelId::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
