// bgs::protocol::account::v2::Identity::Clear, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412AC0B0
void bgs::protocol::account::v2::Identity::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    account_ = GOOGLE_ULONGLONG(0);
    if (has_game_account()) {
      if (game_account_ != NULL) game_account_->::bgs::protocol::account::v2::GameAccountHandle::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
