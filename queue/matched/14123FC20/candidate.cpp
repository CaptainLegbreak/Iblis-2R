// bgs::protocol::friends::v2::client::ViewFriendsRequest::New, as protoc wrote it in friends_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/friends_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::friends::v2::client::ViewFriendsRequest::SharedCtor() {
  _cached_size_ = 0;
  target_account_id_ = GOOGLE_ULONGLONG(0);
  continuation_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::friends::v2::client::ViewFriendsRequest::ViewFriendsRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.friends.v2.client.ViewFriendsRequest)
}

IBLIS_SHDTOR void bgs::protocol::friends::v2::client::ViewFriendsRequest::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::friends::v2::client::ViewFriendsRequest::~ViewFriendsRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.friends.v2.client.ViewFriendsRequest)
  SharedDtor();
}

// 0x000000014123FC20
bgs::protocol::friends::v2::client::ViewFriendsRequest* bgs::protocol::friends::v2::client::ViewFriendsRequest::New() const {
  return new ViewFriendsRequest;
}
