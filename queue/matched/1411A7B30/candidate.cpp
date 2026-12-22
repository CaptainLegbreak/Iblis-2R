// bgs::protocol::channel::v2::ChannelMembershipState::~ChannelMembershipState, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::channel::v2::ChannelMembershipState::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::ChannelMembershipState::~ChannelMembershipState() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.ChannelMembershipState)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::channel::v2::ChannelMembershipState::ChannelMembershipState() {}

// 0x00000001411A7B30 thunk vdtor:bgs::protocol::channel::v2::ChannelMembershipState
