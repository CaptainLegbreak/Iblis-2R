// bgs::protocol::channel::v2::ChannelId::~ChannelId, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ChannelId* ChannelId_default_instance_;   // 0x0000000141E0F9B8
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::channel::v2::ChannelId::SharedDtor() {
  if (this != ChannelId_default_instance_) {
    delete host_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::ChannelId::~ChannelId() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.ChannelId)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::channel::v2::ChannelId::ChannelId() {}

// 0x000000014119CC90 thunk vdtor:bgs::protocol::channel::v2::ChannelId
