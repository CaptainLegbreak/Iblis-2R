// bgs::protocol::channel::ChannelRole::New, as protoc wrote it in channel_role_set.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/channel_role_set.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ChannelRole* ChannelRole_default_instance_;   // 0x0000000141E10018
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::ChannelRole::SharedCtor() {
  _cached_size_ = 0;
  id_ = 0u;
  state_ = NULL;
  privilege_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::ChannelRole::ChannelRole()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.ChannelRole)
}

IBLIS_SHDTOR void bgs::protocol::channel::ChannelRole::SharedDtor() {
  if (this != ChannelRole_default_instance_) {
    delete state_;
    delete privilege_;
  }
}

IBLIS_DTOR bgs::protocol::channel::ChannelRole::~ChannelRole() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.ChannelRole)
  SharedDtor();
}

// 0x0000000141237FA0
bgs::protocol::channel::ChannelRole* bgs::protocol::channel::ChannelRole::New() const {
  return new ChannelRole;
}
