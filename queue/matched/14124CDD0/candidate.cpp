// bgs::protocol::notification::v2::client::UserDescription::~UserDescription, as protoc wrote it in notification_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::notification::v2::client::UserDescription::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::notification::v2::client::UserDescription::~UserDescription() {
  // @@protoc_insertion_point(destructor:bgs.protocol.notification.v2.client.UserDescription)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::notification::v2::client::UserDescription::UserDescription() {}

// 0x000000014124CDD0 thunk vdtor:bgs::protocol::notification::v2::client::UserDescription
