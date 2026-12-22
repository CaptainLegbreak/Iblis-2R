// bgs::protocol::channel::v1::ChannelInfo::~ChannelInfo, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ChannelInfo* ChannelInfo_default_instance_;   // 0x0000000141E10440
}  // namespace v1
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::channel::v1::ChannelInfo::SharedDtor() {
  if (this != ChannelInfo_default_instance_) {
    delete description_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v1::ChannelInfo::~ChannelInfo() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v1.ChannelInfo)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::channel::v1::ChannelInfo::ChannelInfo() {}

// 0x000000014129A5A0 thunk vdtor:bgs::protocol::channel::v1::ChannelInfo
