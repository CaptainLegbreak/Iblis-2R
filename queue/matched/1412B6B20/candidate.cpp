// bgs::protocol::notification::v2::client::NotificationReceivedNotification::New, as protoc wrote it in notification_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/notification_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::notification::v2::client::NotificationReceivedNotification::SharedCtor() {
  _cached_size_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::notification::v2::client::NotificationReceivedNotification::NotificationReceivedNotification()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.notification.v2.client.NotificationReceivedNotification)
}

IBLIS_SHDTOR void bgs::protocol::notification::v2::client::NotificationReceivedNotification::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::notification::v2::client::NotificationReceivedNotification::~NotificationReceivedNotification() {
  // @@protoc_insertion_point(destructor:bgs.protocol.notification.v2.client.NotificationReceivedNotification)
  SharedDtor();
}

// 0x00000001412B6B20
bgs::protocol::notification::v2::client::NotificationReceivedNotification* bgs::protocol::notification::v2::client::NotificationReceivedNotification::New() const {
  return new NotificationReceivedNotification;
}
