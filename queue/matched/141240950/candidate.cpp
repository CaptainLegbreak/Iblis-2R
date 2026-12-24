// bgs::protocol::friends::v2::client::SendInvitationRequest::Clear, as protoc wrote it in friends_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_REPEATED_CLEAR __declspec(noinline)
#include "bgs/low/pb/client/api/client/v2/friends_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// friends_types.pb.cc, inlined here by link-time code generation
__forceinline void bgs::protocol::friends::v2::client::SendInvitationTarget::Clear() {
  if (has_name()) {
    if (name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
      name_->clear();
    }
  }
  clear_type();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// friends_types.pb.cc, inlined here by link-time code generation
__forceinline void bgs::protocol::friends::v2::client::SendInvitationOptions::Clear() {
  level_ = 0u;
  attributes_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x0000000141240950
void bgs::protocol::friends::v2::client::SendInvitationRequest::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    if (has_target()) {
      if (target_ != NULL) target_->::bgs::protocol::friends::v2::client::SendInvitationTarget::Clear();
    }
    if (has_options()) {
      if (options_ != NULL) options_->::bgs::protocol::friends::v2::client::SendInvitationOptions::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
