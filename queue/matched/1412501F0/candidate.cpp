// bgs::protocol::notification::v2::client::SendNotificationRequest::IsInitialized, as protoc wrote it in notification_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/notification_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412501F0
bool bgs::protocol::notification::v2::client::SendNotificationRequest::IsInitialized() const {

  if (has_options()) {
    if (!this->options().IsInitialized()) return false;
  }
  return true;
}
