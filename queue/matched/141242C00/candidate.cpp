// bgs::protocol::friends::v2::client::UpdateFriendStateRequest::Clear, as protoc wrote it in friends_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_REPEATED_CLEAR __declspec(noinline)
#include "bgs/low/pb/client/api/client/v2/friends_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// friends_types.pb.cc, inlined here by link-time code generation
__forceinline void bgs::protocol::friends::v2::client::UpdateFriendStateOptions::Clear() {
  attributes_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x0000000141242C00
void bgs::protocol::friends::v2::client::UpdateFriendStateRequest::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    target_account_id_ = GOOGLE_ULONGLONG(0);
    if (has_options()) {
      if (options_ != NULL) options_->::bgs::protocol::friends::v2::client::UpdateFriendStateOptions::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
