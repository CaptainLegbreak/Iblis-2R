// bgs::protocol::channel::v2::membership::SubscribeResponse::IsInitialized, as protoc wrote it in channel_membership_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_membership_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411FAB10
bool bgs::protocol::channel::v2::membership::SubscribeResponse::IsInitialized() const {

  if (has_state()) {
    if (!this->state().IsInitialized()) return false;
  }
  return true;
}
