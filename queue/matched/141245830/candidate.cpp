// bgs::protocol::friends::v2::client::FriendAddedNotification::~FriendAddedNotification, as protoc wrote it in friends_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/friends_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::friends::v2::client::FriendAddedNotification::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::friends::v2::client::FriendAddedNotification::~FriendAddedNotification() {
  // @@protoc_insertion_point(destructor:bgs.protocol.friends.v2.client.FriendAddedNotification)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::friends::v2::client::FriendAddedNotification::FriendAddedNotification() {}

// 0x0000000141245830 thunk vdtor:bgs::protocol::friends::v2::client::FriendAddedNotification
