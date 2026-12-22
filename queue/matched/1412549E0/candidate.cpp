// bgs::protocol::notification::v1::Subscription::IsInitialized, as protoc wrote it in notification_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412549E0
bool bgs::protocol::notification::v1::Subscription::IsInitialized() const {

  if (!::google::protobuf::internal::AllAreInitialized(this->target())) return false;
  if (has_subscriber()) {
    if (!this->subscriber().IsInitialized()) return false;
  }
  return true;
}
