// bgs::protocol::account::v1::GameSessionInfo::Clear, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411832F0
void bgs::protocol::account::v1::GameSessionInfo::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<GameSessionInfo*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 255) {
    ZR_(start_time_, parental_controls_active_);
    if (has_location()) {
      if (location_ != NULL) location_->::bgs::protocol::account::v1::GameSessionLocation::Clear();
    }
    start_time_sec_ = GOOGLE_ULONGLONG(0);
    if (has_igr_id()) {
      if (igr_id_ != NULL) igr_id_->::bgs::protocol::account::v1::IgrId::Clear();
    }
    platform_id_ = 0u;
  }
  igr_paid_ = false;

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
