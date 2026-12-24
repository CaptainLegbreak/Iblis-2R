// Blizzard::Telemetry::Fenway::Client::ItemConsumed::Clear, as protoc wrote it in item_consumed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_consumed.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140CE16F0
void Blizzard::Telemetry::Fenway::Client::ItemConsumed::Clear() {
  if (_has_bits_[0 / 32] & 7) {
    if (has_user_data()) {
      if (user_data_ != NULL) user_data_->::Blizzard::Telemetry::Fenway::Client::UserData::Clear();
    }
    if (has_item()) {
      if (item_ != NULL) item_->::Blizzard::Telemetry::Fenway::Client::Item::Clear();
    }
    if (has_game_context()) {
      if (game_context_ != NULL) game_context_->::Blizzard::Telemetry::Fenway::Client::GameContext::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
