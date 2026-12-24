// bgs::protocol::channel::ChannelRole::mutable_privilege, as protoc wrote it in channel_role_set.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_ChannelRole_privilege
#include "bgs/low/pb/client/channel_role_set.pb.h"
#include "bgs/low/pb/client/channel_role_set.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::channel::ChannelPrivilegeSet::SharedCtor() {
  _cached_size_ = 0;
  can_invite_ = false;
  can_invite_with_reservation_ = false;
  can_revoke_other_invitation_ = false;
  can_revoke_own_invitation_ = false;
  can_kick_ = false;
  can_dissolve_ = false;
  can_set_privacy_ = false;
  can_send_message_ = false;
  can_receive_message_ = false;
  can_set_attribute_ = false;
  can_set_other_member_attribute_ = false;
  can_set_own_member_attribute_ = false;
  can_enter_game_ = false;
  can_suggest_ = false;
  can_approve_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::ChannelPrivilegeSet::ChannelPrivilegeSet()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.ChannelPrivilegeSet)
}

IBLIS_SHDTOR void bgs::protocol::channel::ChannelPrivilegeSet::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::channel::ChannelPrivilegeSet::~ChannelPrivilegeSet() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.ChannelPrivilegeSet)
  SharedDtor();
}

// 0x0000000141236150
::bgs::protocol::channel::ChannelPrivilegeSet* bgs::protocol::channel::ChannelRole::mutable_privilege() {
  set_has_privilege();
  if (privilege_ == NULL) privilege_ = new ::bgs::protocol::channel::ChannelPrivilegeSet;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.ChannelRole.privilege)
  return privilege_;
}
