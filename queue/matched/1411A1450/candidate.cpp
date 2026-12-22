// bgs::protocol::channel::v2::CreateChannelOptions::IsInitialized, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411A1450
bool bgs::protocol::channel::v2::CreateChannelOptions::IsInitialized() const {

  if (has_member()) {
    if (!this->member().IsInitialized()) return false;
  }
  return true;
}
