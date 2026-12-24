// bgs::protocol::channel::v2::SubscribeResponse::IsInitialized, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141161140
bool bgs::protocol::channel::v2::SubscribeResponse::IsInitialized() const {

  if (has_channel()) {
    if (!this->channel().IsInitialized()) return false;
  }
  return true;
}
