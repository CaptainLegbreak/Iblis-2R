// Blizzard::Telemetry::Fenway::Client::PlayerDied::New, as protoc wrote it in game_player_died.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "game_player_died.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::PlayerDied::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  player_death_details_ = NULL;
  inventory_state_ = NULL;
  skill_state_ = NULL;
  character_details_ = NULL;
  game_context_ = NULL;
  attacker_state_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::PlayerDied::PlayerDied()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.PlayerDied)
}

// 0x00000001407303B0
Blizzard::Telemetry::Fenway::Client::PlayerDied* Blizzard::Telemetry::Fenway::Client::PlayerDied::New() const {
  return new PlayerDied;
}
