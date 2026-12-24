// bgs::protocol::channel::v1::Member::Clear, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_REPEATED_CLEAR __declspec(noinline)
#include "bgs/low/pb/client/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// channel_types.pb.cc, inlined here by link-time code generation
__forceinline void bgs::protocol::channel::v1::MemberAccountInfo::Clear() {
  if (has_battle_tag()) {
    if (battle_tag_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
      battle_tag_->clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// channel_types.pb.cc, inlined here by link-time code generation
__forceinline void bgs::protocol::channel::v1::MemberState::Clear() {
  if (_has_bits_[0 / 32] & 12) {
    privileges_ = GOOGLE_ULONGLONG(0);
    if (has_info()) {
      if (info_ != NULL) info_->::bgs::protocol::channel::v1::MemberAccountInfo::Clear();
    }
  }
  attribute_.Clear();
  role_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x000000014129D920
void bgs::protocol::channel::v1::Member::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    if (has_identity()) {
      if (identity_ != NULL) identity_->::bgs::protocol::Identity::Clear();
    }
    if (has_state()) {
      if (state_ != NULL) state_->::bgs::protocol::channel::v1::MemberState::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
