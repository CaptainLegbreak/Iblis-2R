// bgs::protocol::friends::v2::client::GetFriendsRequest::Clear, as protoc wrote it in friends_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/friends_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// friends_types.pb.cc, inlined here by link-time code generation
__forceinline void bgs::protocol::friends::v2::client::GetFriendsOptions::Clear() {
  fetch_names_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x000000014123E970
void bgs::protocol::friends::v2::client::GetFriendsRequest::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    if (has_options()) {
      if (options_ != NULL) options_->::bgs::protocol::friends::v2::client::GetFriendsOptions::Clear();
    }
    continuation_ = GOOGLE_ULONGLONG(0);
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
