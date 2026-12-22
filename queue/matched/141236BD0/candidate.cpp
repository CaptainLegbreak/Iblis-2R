// bgs::protocol::channel::ChannelPrivilegeSet::~ChannelPrivilegeSet, as protoc wrote it in channel_role_set.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/channel_role_set.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::channel::ChannelPrivilegeSet::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::channel::ChannelPrivilegeSet::~ChannelPrivilegeSet() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.ChannelPrivilegeSet)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::channel::ChannelPrivilegeSet::ChannelPrivilegeSet() {}

// 0x0000000141236BD0 thunk vdtor:bgs::protocol::channel::ChannelPrivilegeSet
