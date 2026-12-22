// bgs::protocol::notification::v2::client::NotificationReceivedNotification::~NotificationReceivedNotification, as protoc wrote it in notification_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/notification_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::notification::v2::client::NotificationReceivedNotification::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::notification::v2::client::NotificationReceivedNotification::~NotificationReceivedNotification() {
  // @@protoc_insertion_point(destructor:bgs.protocol.notification.v2.client.NotificationReceivedNotification)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::notification::v2::client::NotificationReceivedNotification::NotificationReceivedNotification() {}

// 0x00000001412B6AA0 thunk vdtor:bgs::protocol::notification::v2::client::NotificationReceivedNotification
