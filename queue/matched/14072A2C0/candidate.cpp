// Blizzard::Telemetry::Fenway::Client::GameEnded::New, as protoc wrote it in game_ended.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "game_ended.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::GameEnded::SharedCtor() {
  _cached_size_ = 0;
  game_session_details_ = NULL;
  inventory_state_ = NULL;
  skill_state_ = NULL;
  character_details_ = NULL;
  game_context_ = NULL;
  user_data_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::GameEnded::GameEnded()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.GameEnded)
}

// 0x000000014072A2C0
Blizzard::Telemetry::Fenway::Client::GameEnded* Blizzard::Telemetry::Fenway::Client::GameEnded::New() const {
  return new GameEnded;
}
