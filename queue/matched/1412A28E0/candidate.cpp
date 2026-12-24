// bgs::protocol::session::v1::GameSessionInfo::Clear, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// session_types.pb.cc, inlined here by link-time code generation
__forceinline void bgs::protocol::session::v1::GameSessionLocation::Clear() {
  if (_has_bits_[0 / 32] & 7) {
    if (has_ip_address()) {
      if (ip_address_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        ip_address_->clear();
      }
    }
    country_ = 0u;
    if (has_city()) {
      if (city_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        city_->clear();
      }
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// session_types.pb.cc, inlined here by link-time code generation
__forceinline void bgs::protocol::session::v1::IgrId::Clear() {
  clear_type();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x00000001412A28E0
void bgs::protocol::session::v1::GameSessionInfo::Clear() {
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
      if (location_ != NULL) location_->::bgs::protocol::session::v1::GameSessionLocation::Clear();
    }
    start_time_sec_ = GOOGLE_ULONGLONG(0);
    if (has_igr_id()) {
      if (igr_id_ != NULL) igr_id_->::bgs::protocol::session::v1::IgrId::Clear();
    }
    platform_id_ = 0u;
  }
  igr_paid_ = false;

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
