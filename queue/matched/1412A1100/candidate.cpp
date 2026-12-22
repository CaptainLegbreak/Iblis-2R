// bgs::protocol::session::v1::SessionState::Clear, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412A1100
void bgs::protocol::session::v1::SessionState::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<SessionState*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 255) {
    ZR_(last_tick_time_, create_time_);
    ZR_(parental_controls_active_, has_benefactor_);
    if (has_handle()) {
      if (handle_ != NULL) handle_->::bgs::protocol::account::v1::GameAccountHandle::Clear();
    }
    if (has_client_address()) {
      if (client_address_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        client_address_->clear();
      }
    }
    if (has_location()) {
      if (location_ != NULL) location_->::bgs::protocol::account::v1::GameSessionLocation::Clear();
    }
  }
  if (_has_bits_[8 / 32] & 7936) {
    ZR_(deductible_, igr_paid_);
    if (has_igr_id()) {
      if (igr_id_ != NULL) igr_id_->::bgs::protocol::account::v1::IgrId::Clear();
    }
    expire_time_ms_ = GOOGLE_ULONGLONG(0);
    if (has_mac_address()) {
      if (mac_address_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        mac_address_->clear();
      }
    }
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
