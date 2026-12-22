// bgs::protocol::account::v1::ParentalControlInfo::Clear, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014117F650
void bgs::protocol::account::v1::ParentalControlInfo::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<ParentalControlInfo*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 223) {
    ZR_(minutes_per_day_, minutes_per_week_);
    ZR_(can_receive_voice_, can_use_profile_);
    if (has_timezone()) {
      if (timezone_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        timezone_->clear();
      }
    }
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  play_schedule_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
