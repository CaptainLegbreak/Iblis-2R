// bgs::protocol::account::v1::GetGameAccountStateRequest::Clear, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141212360
void bgs::protocol::account::v1::GetGameAccountStateRequest::Clear() {
  if (_has_bits_[0 / 32] & 15) {
    if (has_account_id()) {
      if (account_id_ != NULL) account_id_->::bgs::protocol::EntityId::Clear();
    }
    if (has_game_account_id()) {
      if (game_account_id_ != NULL) game_account_id_->::bgs::protocol::EntityId::Clear();
    }
    if (has_options()) {
      if (options_ != NULL) options_->::bgs::protocol::account::v1::GameAccountFieldOptions::Clear();
    }
    if (has_tags()) {
      if (tags_ != NULL) tags_->::bgs::protocol::account::v1::GameAccountFieldTags::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
