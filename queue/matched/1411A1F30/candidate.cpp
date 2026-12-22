// bgs::protocol::channel::v2::GetPublicChannelTypesOptions::Clear, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411A1F30
void bgs::protocol::channel::v2::GetPublicChannelTypesOptions::Clear() {
  if (has_type()) {
    if (type_ != NULL) type_->::bgs::protocol::channel::v2::UniqueChannelType::Clear();
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
