// bgs::protocol::friends::v2::client::ReceivedInvitation::~ReceivedInvitation, as protoc wrote it in friends_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v2/friends_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace friends {
namespace v2 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ReceivedInvitation* ReceivedInvitation_default_instance_;   // 0x0000000141E0FBF0
}  // namespace client
}  // namespace v2
}  // namespace friends
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::friends::v2::client::ReceivedInvitation::SharedDtor() {
  if (this != ReceivedInvitation_default_instance_) {
    delete inviter_;
    delete invitee_;
  }
}

IBLIS_DTOR bgs::protocol::friends::v2::client::ReceivedInvitation::~ReceivedInvitation() {
  // @@protoc_insertion_point(destructor:bgs.protocol.friends.v2.client.ReceivedInvitation)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::friends::v2::client::ReceivedInvitation::ReceivedInvitation() {}

// 0x00000001411D3D20 thunk vdtor:bgs::protocol::friends::v2::client::ReceivedInvitation
