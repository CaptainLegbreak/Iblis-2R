// bgs::protocol::friends::v2::client::IsFriendRequest::New, as protoc wrote it in friends_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/friends_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::friends::v2::client::IsFriendRequest::SharedCtor() {
  _cached_size_ = 0;
  target_account_id_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::friends::v2::client::IsFriendRequest::IsFriendRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.friends.v2.client.IsFriendRequest)
}

IBLIS_SHDTOR void bgs::protocol::friends::v2::client::IsFriendRequest::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::friends::v2::client::IsFriendRequest::~IsFriendRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.friends.v2.client.IsFriendRequest)
  SharedDtor();
}

// 0x000000014123F6C0
bgs::protocol::friends::v2::client::IsFriendRequest* bgs::protocol::friends::v2::client::IsFriendRequest::New() const {
  return new IsFriendRequest;
}
