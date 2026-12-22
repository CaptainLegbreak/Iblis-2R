// bgs::protocol::presence::v1::ChannelState::~ChannelState, as protoc wrote it in presence_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/presence_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace presence {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ChannelState* ChannelState_default_instance_;   // 0x0000000141E0F970
}  // namespace v1
}  // namespace presence
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::presence::v1::ChannelState::SharedDtor() {
  if (this != ChannelState_default_instance_) {
    delete entity_id_;
  }
}

IBLIS_DTOR bgs::protocol::presence::v1::ChannelState::~ChannelState() {
  // @@protoc_insertion_point(destructor:bgs.protocol.presence.v1.ChannelState)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::presence::v1::ChannelState::ChannelState() {}

// 0x0000000141195730 thunk vdtor:bgs::protocol::presence::v1::ChannelState
