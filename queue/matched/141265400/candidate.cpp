// bgs::protocol::channel::v2::server::MemberStateChangedNotification::~MemberStateChangedNotification, as protoc wrote it in channel_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/server/v2/channel_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
namespace server {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static MemberStateChangedNotification* MemberStateChangedNotification_default_instance_;   // 0x0000000141E10210
}  // namespace server
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::channel::v2::server::MemberStateChangedNotification::SharedDtor() {
  if (this != MemberStateChangedNotification_default_instance_) {
    delete agent_id_;
    delete channel_id_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::server::MemberStateChangedNotification::~MemberStateChangedNotification() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.server.MemberStateChangedNotification)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::channel::v2::server::MemberStateChangedNotification::MemberStateChangedNotification() {}

// 0x0000000141265400 thunk vdtor:bgs::protocol::channel::v2::server::MemberStateChangedNotification
