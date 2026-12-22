// Blizzard::Telemetry::Fenway::Client::ItemTransmogrified::Clear, as protoc wrote it in item_transmogrified.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_transmogrified.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140736C70
void Blizzard::Telemetry::Fenway::Client::ItemTransmogrified::Clear() {
  if (_has_bits_[0 / 32] & 11) {
    if (has_user_data()) {
      if (user_data_ != NULL) user_data_->::Blizzard::Telemetry::Fenway::Client::UserData::Clear();
    }
    if (has_game_context()) {
      if (game_context_ != NULL) game_context_->::Blizzard::Telemetry::Fenway::Client::GameContext::Clear();
    }
    if (has_output_item()) {
      if (output_item_ != NULL) output_item_->::Blizzard::Telemetry::Fenway::Client::ItemDetails::Clear();
    }
  }
  input_items_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
