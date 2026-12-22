// bgs::protocol::notification::v2::client::SendNotificationRequest::Clear, as protoc wrote it in notification_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/notification_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014124FC70
void bgs::protocol::notification::v2::client::SendNotificationRequest::Clear() {
  if (has_options()) {
    if (options_ != NULL) options_->::bgs::protocol::notification::v2::client::SendNotificationOptions::Clear();
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
