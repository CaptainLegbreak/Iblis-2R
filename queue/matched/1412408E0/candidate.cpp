// bgs::protocol::friends::v2::client::SendInvitationRequest::New, as protoc wrote it in friends_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "bgs/low/pb/client/api/client/v2/friends_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::friends::v2::client::SendInvitationRequest::SharedCtor() {
  _cached_size_ = 0;
  target_ = NULL;
  options_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::friends::v2::client::SendInvitationRequest::SendInvitationRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.friends.v2.client.SendInvitationRequest)
}

// 0x00000001412408E0
bgs::protocol::friends::v2::client::SendInvitationRequest* bgs::protocol::friends::v2::client::SendInvitationRequest::New() const {
  return new SendInvitationRequest;
}
