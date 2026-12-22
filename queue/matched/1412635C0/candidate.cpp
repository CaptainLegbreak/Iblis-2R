// bgs::protocol::channel::v2::server::ChannelStateChangedNotification::New, as protoc wrote it in channel_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/server/v2/channel_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
namespace server {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ChannelStateChangedNotification* ChannelStateChangedNotification_default_instance_;   // 0x0000000141E10208
}  // namespace server
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v2::server::ChannelStateChangedNotification::SharedCtor() {
  _cached_size_ = 0;
  agent_id_ = NULL;
  channel_id_ = NULL;
  assignment_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::server::ChannelStateChangedNotification::ChannelStateChangedNotification()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.server.ChannelStateChangedNotification)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::server::ChannelStateChangedNotification::SharedDtor() {
  if (this != ChannelStateChangedNotification_default_instance_) {
    delete agent_id_;
    delete channel_id_;
    delete assignment_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::server::ChannelStateChangedNotification::~ChannelStateChangedNotification() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.server.ChannelStateChangedNotification)
  SharedDtor();
}

// 0x00000001412635C0
bgs::protocol::channel::v2::server::ChannelStateChangedNotification* bgs::protocol::channel::v2::server::ChannelStateChangedNotification::New() const {
  return new ChannelStateChangedNotification;
}
