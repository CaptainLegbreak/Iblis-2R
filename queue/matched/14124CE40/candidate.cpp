// bgs::protocol::notification::v2::client::UserDescription::New, as protoc wrote it in notification_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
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

// 0x000000014124CE40
bgs::protocol::notification::v2::client::UserDescription* bgs::protocol::notification::v2::client::UserDescription::New() const {
  return new UserDescription;
}
