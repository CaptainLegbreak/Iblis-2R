// bgs::protocol::notification::v2::client::Notification::mutable_target, as protoc wrote it in notification_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_Notification_target
#include "bgs/low/pb/client/api/client/v2/notification_types.pb.h"
#include "bgs/low/pb/client/api/client/v2/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::notification::v2::client::UserDescription::SharedCtor() {
  _cached_size_ = 0;
  account_id_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::notification::v2::client::UserDescription::UserDescription()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.notification.v2.client.UserDescription)
}

IBLIS_SHDTOR void bgs::protocol::notification::v2::client::UserDescription::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::notification::v2::client::UserDescription::~UserDescription() {
  // @@protoc_insertion_point(destructor:bgs.protocol.notification.v2.client.UserDescription)
  SharedDtor();
}

// 0x000000014124C0B0
::bgs::protocol::notification::v2::client::UserDescription* bgs::protocol::notification::v2::client::Notification::mutable_target() {
  set_has_target();
  if (target_ == NULL) target_ = new ::bgs::protocol::notification::v2::client::UserDescription;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.notification.v2.client.Notification.target)
  return target_;
}
