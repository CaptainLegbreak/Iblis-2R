// bgs::protocol::channel::v2::server::MemberRoleChangedNotification::New, as protoc wrote it in channel_listener.pb.cc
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
static MemberRoleChangedNotification* MemberRoleChangedNotification_default_instance_;   // 0x0000000141E10200
}  // namespace server
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v2::server::MemberRoleChangedNotification::SharedCtor() {
  _cached_size_ = 0;
  agent_id_ = NULL;
  channel_id_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::server::MemberRoleChangedNotification::MemberRoleChangedNotification()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.server.MemberRoleChangedNotification)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::server::MemberRoleChangedNotification::SharedDtor() {
  if (this != MemberRoleChangedNotification_default_instance_) {
    delete agent_id_;
    delete channel_id_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::server::MemberRoleChangedNotification::~MemberRoleChangedNotification() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.server.MemberRoleChangedNotification)
  SharedDtor();
}

// 0x0000000141265F60
bgs::protocol::channel::v2::server::MemberRoleChangedNotification* bgs::protocol::channel::v2::server::MemberRoleChangedNotification::New() const {
  return new MemberRoleChangedNotification;
}
