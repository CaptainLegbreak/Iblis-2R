// bgs::protocol::notification::v2::client::NotificationReceivedNotification::ByteSize, as protoc wrote it in notification_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/notification_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412B6E00
int bgs::protocol::notification::v2::client::NotificationReceivedNotification::ByteSize() const {
  int total_size = 0;

  // repeated .bgs.protocol.notification.v2.client.Notification notifications = 1;
  total_size += 1 * this->notifications_size();
  for (int i = 0; i < this->notifications_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->notifications(i));
  }

  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
