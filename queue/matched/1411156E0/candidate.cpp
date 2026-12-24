// bgs::protocol::channel::v2::Channel::mutable_role_set, as protoc wrote it in channel_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_LOCAL
#define IBLIS_KEPT_Channel_role_set
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "bgs/low/pb/client/channel_role_set.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ChannelRoleSet* ChannelRoleSet_default_instance_;   // 0x0000000141D20DF8
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::ChannelRoleSet::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::ChannelRoleSet::ChannelRoleSet()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.ChannelRoleSet)
}

// 0x00000001411156E0
::bgs::protocol::channel::ChannelRoleSet* bgs::protocol::channel::v2::Channel::mutable_role_set() {
  set_has_role_set();
  if (role_set_ == NULL) role_set_ = new ::bgs::protocol::channel::ChannelRoleSet;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.v2.Channel.role_set)
  return role_set_;
}
