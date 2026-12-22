// Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged::New, as protoc wrote it in game_player_activity_changed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "game_player_activity_changed.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  segment_details_ = NULL;
  inventory_state_ = NULL;
  skill_state_ = NULL;
  character_details_ = NULL;
  game_context_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged::PlayerActivityChanged()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.PlayerActivityChanged)
}

// 0x0000000140D6A1A0
Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged* Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged::New() const {
  return new PlayerActivityChanged;
}
