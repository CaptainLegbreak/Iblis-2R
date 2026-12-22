// bgs::protocol::friends::v2::client::UpdateFriendStateRequest::~UpdateFriendStateRequest, as protoc wrote it in friends_service.pb.cc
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

IBLIS_SHDTOR void bgs::protocol::friends::v2::client::UpdateFriendStateRequest::SharedDtor() {
  if (this != UpdateFriendStateRequest_default_instance_) {
    delete options_;
  }
}

IBLIS_DTOR bgs::protocol::friends::v2::client::UpdateFriendStateRequest::~UpdateFriendStateRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.friends.v2.client.UpdateFriendStateRequest)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::friends::v2::client::UpdateFriendStateRequest::UpdateFriendStateRequest() {}

// 0x0000000141242B00 thunk vdtor:bgs::protocol::friends::v2::client::UpdateFriendStateRequest
