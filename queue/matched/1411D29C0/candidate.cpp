// bgs::protocol::friends::v2::client::AcceptInvitationOptions::New, as protoc wrote it in friends_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/friends_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::friends::v2::client::AcceptInvitationOptions::SharedCtor() {
  _cached_size_ = 0;
  level_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::friends::v2::client::AcceptInvitationOptions::AcceptInvitationOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.friends.v2.client.AcceptInvitationOptions)
}

IBLIS_SHDTOR void bgs::protocol::friends::v2::client::AcceptInvitationOptions::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::friends::v2::client::AcceptInvitationOptions::~AcceptInvitationOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.friends.v2.client.AcceptInvitationOptions)
  SharedDtor();
}

// 0x00000001411D29C0
bgs::protocol::friends::v2::client::AcceptInvitationOptions* bgs::protocol::friends::v2::client::AcceptInvitationOptions::New() const {
  return new AcceptInvitationOptions;
}
