// bgs::protocol::notification::v2::client::SendNotificationOptions::IsInitialized, as protoc wrote it in notification_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014124E340
bool bgs::protocol::notification::v2::client::SendNotificationOptions::IsInitialized() const {

  if (has_filter()) {
    if (!this->filter().IsInitialized()) return false;
  }
  return true;
}
