// Blizzard::Telemetry::Fenway::Client::GameStarted::New, as protoc wrote it in game_started.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "game_started.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::GameStarted::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  inventory_state_ = NULL;
  skill_state_ = NULL;
  character_details_ = NULL;
  game_context_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::GameStarted::GameStarted()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.GameStarted)
}

// 0x0000000140728540
Blizzard::Telemetry::Fenway::Client::GameStarted* Blizzard::Telemetry::Fenway::Client::GameStarted::New() const {
  return new GameStarted;
}
