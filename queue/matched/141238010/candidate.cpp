// bgs::protocol::channel::ChannelRole::Clear, as protoc wrote it in channel_role_set.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/channel_role_set.pb.h"
#include "google/protobuf/generated_ltcg.h"

// role_types.pb.cc, inlined here by link-time code generation
__forceinline void bgs::protocol::RoleState::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<RoleState*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 29) {
    ZR_(required_, relegation_role_);
    if (has_name()) {
      if (name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        name_->clear();
      }
    }
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  assignable_role_.Clear();
  kickable_role_.Clear();
  removable_role_.Clear();
  mentionable_role_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// channel_role_set.pb.cc, inlined here by link-time code generation
__forceinline void bgs::protocol::channel::ChannelPrivilegeSet::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<ChannelPrivilegeSet*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 255) {
    ZR_(can_invite_, can_send_message_);
  }
  if (_has_bits_[8 / 32] & 32512) {
    ZR_(can_receive_message_, can_approve_);
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x0000000141238010
void bgs::protocol::channel::ChannelRole::Clear() {
  if (_has_bits_[0 / 32] & 7) {
    id_ = 0u;
    if (has_state()) {
      if (state_ != NULL) state_->::bgs::protocol::RoleState::Clear();
    }
    if (has_privilege()) {
      if (privilege_ != NULL) privilege_->::bgs::protocol::channel::ChannelPrivilegeSet::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
