// bgs::protocol::channel::v2::UpdateMemberStateOptions::IsInitialized, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/server/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412BC330
bool bgs::protocol::channel::v2::UpdateMemberStateOptions::IsInitialized() const {

  if (has_member_id()) {
    if (!this->member_id().IsInitialized()) return false;
  }
  return true;
}
