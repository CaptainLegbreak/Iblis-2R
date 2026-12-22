// bgs::protocol::channel::v2::MemberDescription::IsInitialized, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411A9FE0
bool bgs::protocol::channel::v2::MemberDescription::IsInitialized() const {

  if (has_id()) {
    if (!this->id().IsInitialized()) return false;
  }
  return true;
}
