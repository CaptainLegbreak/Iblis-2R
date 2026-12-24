// bgs::protocol::friends::v2::client::UpdateFriendStateNotification::New, as protoc wrote it in friends_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/friends_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::friends::v2::client::UpdateFriendStateNotification::SharedCtor() {
  _cached_size_ = 0;
  agent_account_id_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::friends::v2::client::UpdateFriendStateNotification::UpdateFriendStateNotification()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.friends.v2.client.UpdateFriendStateNotification)
}

IBLIS_SHDTOR void bgs::protocol::friends::v2::client::UpdateFriendStateNotification::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::friends::v2::client::UpdateFriendStateNotification::~UpdateFriendStateNotification() {
  // @@protoc_insertion_point(destructor:bgs.protocol.friends.v2.client.UpdateFriendStateNotification)
  SharedDtor();
}

// 0x0000000141247FA0
bgs::protocol::friends::v2::client::UpdateFriendStateNotification* bgs::protocol::friends::v2::client::UpdateFriendStateNotification::New() const {
  return new UpdateFriendStateNotification;
}
