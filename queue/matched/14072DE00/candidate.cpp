// Blizzard::Telemetry::Fenway::Client::BossKilled::New, as protoc wrote it in game_boss_killed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "game_boss_killed.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::BossKilled::SharedCtor() {
  _cached_size_ = 0;
  act_session_details_ = NULL;
  inventory_state_ = NULL;
  skill_state_ = NULL;
  character_details_ = NULL;
  game_context_ = NULL;
  user_data_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::BossKilled::BossKilled()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.BossKilled)
}

// 0x000000014072DE00
Blizzard::Telemetry::Fenway::Client::BossKilled* Blizzard::Telemetry::Fenway::Client::BossKilled::New() const {
  return new BossKilled;
}
