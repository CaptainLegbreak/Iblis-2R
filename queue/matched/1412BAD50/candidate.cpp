// bgs::protocol::channel::v2::ChannelStateOptions::~ChannelStateOptions, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/server/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::channel::v2::ChannelStateOptions::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::ChannelStateOptions::~ChannelStateOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.ChannelStateOptions)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::channel::v2::ChannelStateOptions::ChannelStateOptions() {}

// 0x00000001412BAD50 thunk vdtor:bgs::protocol::channel::v2::ChannelStateOptions
