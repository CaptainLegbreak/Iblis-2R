// bgs::protocol::channel::ChannelRole::mutable_state, as protoc wrote it in channel_role_set.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_ChannelRole_state
#include "bgs/low/pb/client/channel_role_set.pb.h"
#include "bgs/low/pb/client/role_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static RoleState* RoleState_default_instance_;   // 0x0000000141E104F0
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::RoleState::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  required_ = false;
  unique_ = false;
  relegation_role_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::RoleState::RoleState()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.RoleState)
}

IBLIS_SHDTOR void bgs::protocol::RoleState::SharedDtor() {
  if (name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete name_;
  }
  if (this != RoleState_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::RoleState::~RoleState() {
  // @@protoc_insertion_point(destructor:bgs.protocol.RoleState)
  SharedDtor();
}

// 0x0000000141236080
::bgs::protocol::RoleState* bgs::protocol::channel::ChannelRole::mutable_state() {
  set_has_state();
  if (state_ == NULL) state_ = new ::bgs::protocol::RoleState;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.ChannelRole.state)
  return state_;
}
