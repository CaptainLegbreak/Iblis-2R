// bgs::protocol::friends::v2::client::IsFriendResponse::~IsFriendResponse, as protoc wrote it in friends_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/friends_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::friends::v2::client::IsFriendResponse::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::friends::v2::client::IsFriendResponse::~IsFriendResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.friends.v2.client.IsFriendResponse)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::friends::v2::client::IsFriendResponse::IsFriendResponse() {}

// 0x000000014123F8A0 thunk vdtor:bgs::protocol::friends::v2::client::IsFriendResponse
