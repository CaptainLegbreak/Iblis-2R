// bgs::protocol::channel::v1::ChannelId::IsInitialized, as protoc wrote it in channel_id.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/channel_id.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141271320
bool bgs::protocol::channel::v1::ChannelId::IsInitialized() const {

  if (has_host()) {
    if (!this->host().IsInitialized()) return false;
  }
  return true;
}
