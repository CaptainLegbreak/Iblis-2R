// bgs::protocol::notification::v1::UnsubscribeRequest::IsInitialized, as protoc wrote it in notification_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/notification_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412515B0
bool bgs::protocol::notification::v1::UnsubscribeRequest::IsInitialized() const {

  if (has_subscription()) {
    if (!this->subscription().IsInitialized()) return false;
  }
  return true;
}
