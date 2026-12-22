// bgs::protocol::friends::v2::client::IsFriendResponse::New, as protoc wrote it in friends_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/friends_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::friends::v2::client::IsFriendResponse::SharedCtor() {
  _cached_size_ = 0;
  result_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::friends::v2::client::IsFriendResponse::IsFriendResponse()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.friends.v2.client.IsFriendResponse)
}

IBLIS_SHDTOR void bgs::protocol::friends::v2::client::IsFriendResponse::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::friends::v2::client::IsFriendResponse::~IsFriendResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.friends.v2.client.IsFriendResponse)
  SharedDtor();
}

// 0x000000014123F910
bgs::protocol::friends::v2::client::IsFriendResponse* bgs::protocol::friends::v2::client::IsFriendResponse::New() const {
  return new IsFriendResponse;
}
