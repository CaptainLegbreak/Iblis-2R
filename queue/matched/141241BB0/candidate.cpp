// bgs::protocol::friends::v2::client::AcceptInvitationRequest::Clear, as protoc wrote it in friends_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/friends_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// friends_types.pb.cc, inlined here by link-time code generation
__forceinline void bgs::protocol::friends::v2::client::AcceptInvitationOptions::Clear() {
  level_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x0000000141241BB0
void bgs::protocol::friends::v2::client::AcceptInvitationRequest::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    invitation_id_ = GOOGLE_ULONGLONG(0);
    if (has_options()) {
      if (options_ != NULL) options_->::bgs::protocol::friends::v2::client::AcceptInvitationOptions::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
