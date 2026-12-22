// bgs::protocol::channel::v2::ChannelInvitation::Clear, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411AA1C0
void bgs::protocol::channel::v2::ChannelInvitation::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<ChannelInvitation*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 127) {
    ZR_(creation_time_, expiration_time_);
    id_ = GOOGLE_ULONGLONG(0);
    if (has_inviter()) {
      if (inviter_ != NULL) inviter_->::bgs::protocol::channel::v2::MemberDescription::Clear();
    }
    if (has_invitee()) {
      if (invitee_ != NULL) invitee_->::bgs::protocol::channel::v2::MemberDescription::Clear();
    }
    if (has_channel()) {
      if (channel_ != NULL) channel_->::bgs::protocol::channel::v2::ChannelDescription::Clear();
    }
    if (has_slot()) {
      if (slot_ != NULL) slot_->::bgs::protocol::channel::v2::ChannelSlot::Clear();
    }
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
