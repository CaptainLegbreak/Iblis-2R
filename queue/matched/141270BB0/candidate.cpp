// bgs::protocol::channel::v1::ChannelId::~ChannelId, as protoc wrote it in channel_id.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v1/channel_id.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ChannelId* ChannelId_default_instance_;   // 0x0000000141E10270
}  // namespace v1
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::channel::v1::ChannelId::SharedDtor() {
  if (this != ChannelId_default_instance_) {
    delete host_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v1::ChannelId::~ChannelId() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v1.ChannelId)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::channel::v1::ChannelId::ChannelId() {}

// 0x0000000141270BB0 thunk vdtor:bgs::protocol::channel::v1::ChannelId
