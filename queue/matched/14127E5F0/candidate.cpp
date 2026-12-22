// bgs::protocol::session::v2::client::SessionId::Clear, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014127E5F0
void bgs::protocol::session::v2::client::SessionId::Clear() {
  if (_has_bits_[0 / 32] & 15) {
    account_id_ = GOOGLE_ULONGLONG(0);
    if (has_game_account()) {
      if (game_account_ != NULL) game_account_->::bgs::protocol::account::v2::GameAccountHandle::Clear();
    }
    if (has_instance_id()) {
      if (instance_id_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        instance_id_->clear();
      }
    }
    region_ = 0u;
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
