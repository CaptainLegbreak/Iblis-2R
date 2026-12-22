// bgs::protocol::channel::v1::ListChannelsOptions::IsInitialized, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141299BA0
bool bgs::protocol::channel::v1::ListChannelsOptions::IsInitialized() const {
  if ((_has_bits_[0] & 0x00000040) != 0x00000040) return false;

  if (has_attribute_filter()) {
    if (!this->attribute_filter().IsInitialized()) return false;
  }
  return true;
}
