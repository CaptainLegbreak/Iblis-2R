// bgs::protocol::channel::v2::AttributeAssignment::IsInitialized, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014119ECD0
bool bgs::protocol::channel::v2::AttributeAssignment::IsInitialized() const {

  if (has_member_id()) {
    if (!this->member_id().IsInitialized()) return false;
  }
  return true;
}
