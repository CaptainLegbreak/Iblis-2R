// bgs::protocol::channel::v1::ChannelDescription::~ChannelDescription, as protoc wrote it in channel_types.pb.cc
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
static ChannelDescription* ChannelDescription_default_instance_;   // 0x0000000141E10438
}  // namespace v1
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::channel::v1::ChannelDescription::SharedDtor() {
  if (this != ChannelDescription_default_instance_) {
    delete channel_id_;
    delete state_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v1::ChannelDescription::~ChannelDescription() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v1.ChannelDescription)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::channel::v1::ChannelDescription::ChannelDescription() {}

// 0x0000000141299C10 thunk vdtor:bgs::protocol::channel::v1::ChannelDescription
