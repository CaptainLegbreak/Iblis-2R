// bgs::protocol::channel::v2::GetChannelResponse::IsInitialized, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411E30B0
bool bgs::protocol::channel::v2::GetChannelResponse::IsInitialized() const {

  if (has_channel()) {
    if (!this->channel().IsInitialized()) return false;
  }
  return true;
}
