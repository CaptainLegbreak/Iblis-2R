// bgs::protocol::channel::v2::ChannelMessage::IsInitialized, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411A4580
bool bgs::protocol::channel::v2::ChannelMessage::IsInitialized() const {

  if (has_author_id()) {
    if (!this->author_id().IsInitialized()) return false;
  }
  return true;
}
