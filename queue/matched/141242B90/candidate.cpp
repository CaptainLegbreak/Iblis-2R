// bgs::protocol::friends::v2::client::UpdateFriendStateRequest::New, as protoc wrote it in friends_service.pb.cc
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
static UpdateFriendStateRequest* UpdateFriendStateRequest_default_instance_;   // 0x0000000141E100A0
}  // namespace client
}  // namespace v2
}  // namespace friends
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::friends::v2::client::UpdateFriendStateRequest::SharedCtor() {
  _cached_size_ = 0;
  target_account_id_ = GOOGLE_ULONGLONG(0);
  options_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::friends::v2::client::UpdateFriendStateRequest::UpdateFriendStateRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.friends.v2.client.UpdateFriendStateRequest)
}

IBLIS_SHDTOR void bgs::protocol::friends::v2::client::UpdateFriendStateRequest::SharedDtor() {
  if (this != UpdateFriendStateRequest_default_instance_) {
    delete options_;
  }
}

IBLIS_DTOR bgs::protocol::friends::v2::client::UpdateFriendStateRequest::~UpdateFriendStateRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.friends.v2.client.UpdateFriendStateRequest)
  SharedDtor();
}

// 0x0000000141242B90
bgs::protocol::friends::v2::client::UpdateFriendStateRequest* bgs::protocol::friends::v2::client::UpdateFriendStateRequest::New() const {
  return new UpdateFriendStateRequest;
}
