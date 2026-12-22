// Blizzard::Telemetry::Fenway::Client::CharacterConverted::Clear, as protoc wrote it in frontend_character_converted.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "frontend_character_converted.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140742E00
void Blizzard::Telemetry::Fenway::Client::CharacterConverted::Clear() {
  if (_has_bits_[0 / 32] & 7) {
    if (has_user_data()) {
      if (user_data_ != NULL) user_data_->::Blizzard::Telemetry::Fenway::Client::UserData::Clear();
    }
    if (has_character_details()) {
      if (character_details_ != NULL) character_details_->::Blizzard::Telemetry::Fenway::Client::CharacterDetails::Clear();
    }
    if (has_game_context()) {
      if (game_context_ != NULL) game_context_->::Blizzard::Telemetry::Fenway::Client::GameContext::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
