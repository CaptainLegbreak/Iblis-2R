// bgs::protocol::channel::ChannelRole::~ChannelRole, as protoc wrote it in channel_role_set.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/channel_role_set.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ChannelRole* ChannelRole_default_instance_;   // 0x0000000141E10018
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::channel::ChannelRole::SharedDtor() {
  if (this != ChannelRole_default_instance_) {
    delete state_;
    delete privilege_;
  }
}

IBLIS_DTOR bgs::protocol::channel::ChannelRole::~ChannelRole() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.ChannelRole)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::channel::ChannelRole::ChannelRole() {}

// 0x0000000141237F00 thunk vdtor:bgs::protocol::channel::ChannelRole
