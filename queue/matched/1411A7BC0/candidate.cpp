// bgs::protocol::channel::v2::ChannelMembershipState::New, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::channel::v2::ChannelMembershipState::SharedCtor() {
  _cached_size_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::ChannelMembershipState::ChannelMembershipState()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.ChannelMembershipState)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::ChannelMembershipState::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::ChannelMembershipState::~ChannelMembershipState() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.ChannelMembershipState)
  SharedDtor();
}

// 0x00000001411A7BC0
bgs::protocol::channel::v2::ChannelMembershipState* bgs::protocol::channel::v2::ChannelMembershipState::New() const {
  return new ChannelMembershipState;
}
