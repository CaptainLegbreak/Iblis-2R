// bgs::protocol::friends::v2::client::ReceivedInvitation::Clear, as protoc wrote it in friends_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_REPEATED_CLEAR __declspec(noinline)
#include "bgs/low/pb/client/api/client/v2/friends_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411D3E60
void bgs::protocol::friends::v2::client::ReceivedInvitation::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<ReceivedInvitation*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 223) {
    ZR_(level_, program_);
    ZR_(creation_time_s_, expiration_time_s_);
    id_ = GOOGLE_ULONGLONG(0);
    if (has_inviter()) {
      if (inviter_ != NULL) inviter_->::bgs::protocol::friends::v2::client::UserDescription::Clear();
    }
    if (has_invitee()) {
      if (invitee_ != NULL) invitee_->::bgs::protocol::friends::v2::client::UserDescription::Clear();
    }
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  attributes_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
