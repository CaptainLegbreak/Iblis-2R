// bgs::protocol::friends::v2::client::GetFriendsRequest::New, as protoc wrote it in friends_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v2/friends_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace friends {
namespace v2 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static GetFriendsRequest* GetFriendsRequest_default_instance_;   // 0x0000000141E10038
}  // namespace client
}  // namespace v2
}  // namespace friends
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::friends::v2::client::GetFriendsRequest::SharedCtor() {
  _cached_size_ = 0;
  options_ = NULL;
  continuation_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::friends::v2::client::GetFriendsRequest::GetFriendsRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.friends.v2.client.GetFriendsRequest)
}

IBLIS_SHDTOR void bgs::protocol::friends::v2::client::GetFriendsRequest::SharedDtor() {
  if (this != GetFriendsRequest_default_instance_) {
    delete options_;
  }
}

IBLIS_DTOR bgs::protocol::friends::v2::client::GetFriendsRequest::~GetFriendsRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.friends.v2.client.GetFriendsRequest)
  SharedDtor();
}

// 0x000000014123E900
bgs::protocol::friends::v2::client::GetFriendsRequest* bgs::protocol::friends::v2::client::GetFriendsRequest::New() const {
  return new GetFriendsRequest;
}
