// bgs::protocol::presence::v1::StateChangedNotification::IsInitialized, as protoc wrote it in presence_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/presence_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412AF2B0
bool bgs::protocol::presence::v1::StateChangedNotification::IsInitialized() const {

  if (has_subscriber_id()) {
    if (!this->subscriber_id().IsInitialized()) return false;
  }
  if (!::google::protobuf::internal::AllAreInitialized(this->state())) return false;
  return true;
}
