// bgs::protocol::authentication::v2::client::LogonRecord::Clear, as protoc wrote it in authentication_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v2/authentication_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141289B70
void bgs::protocol::authentication::v2::client::LogonRecord::Clear() {
  if (_has_bits_[0 / 32] & 61) {
    account_id_ = GOOGLE_ULONGLONG(0);
    if (has_battle_tag()) {
      if (battle_tag_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        battle_tag_->clear();
      }
    }
    if (has_geoip_country()) {
      if (geoip_country_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        geoip_country_->clear();
      }
    }
    if (has_session_key()) {
      if (session_key_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        session_key_->clear();
      }
    }
    employee_only_mode_ = false;
  }
  game_account_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
