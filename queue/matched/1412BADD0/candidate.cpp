// bgs::protocol::channel::v2::ChannelStateOptions::New, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/server/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::channel::v2::ChannelStateOptions::SharedCtor() {
  _cached_size_ = 0;
  privacy_level_ = 1;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::ChannelStateOptions::ChannelStateOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.ChannelStateOptions)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::ChannelStateOptions::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::ChannelStateOptions::~ChannelStateOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.ChannelStateOptions)
  SharedDtor();
}

// 0x00000001412BADD0
bgs::protocol::channel::v2::ChannelStateOptions* bgs::protocol::channel::v2::ChannelStateOptions::New() const {
  return new ChannelStateOptions;
}
