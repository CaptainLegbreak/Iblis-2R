// bgs::protocol::presence::v1::ChannelState::New, as protoc wrote it in presence_types.pb.cc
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

IBLIS_SHCTOR void bgs::protocol::presence::v1::ChannelState::SharedCtor() {
  _cached_size_ = 0;
  entity_id_ = NULL;
  healing_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::presence::v1::ChannelState::ChannelState()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.presence.v1.ChannelState)
}

IBLIS_SHDTOR void bgs::protocol::presence::v1::ChannelState::SharedDtor() {
  if (this != ChannelState_default_instance_) {
    delete entity_id_;
  }
}

IBLIS_DTOR bgs::protocol::presence::v1::ChannelState::~ChannelState() {
  // @@protoc_insertion_point(destructor:bgs.protocol.presence.v1.ChannelState)
  SharedDtor();
}

// 0x00000001411957D0
bgs::protocol::presence::v1::ChannelState* bgs::protocol::presence::v1::ChannelState::New() const {
  return new ChannelState;
}
