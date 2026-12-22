// Blizzard::Telemetry::Fenway::Client::CompletedRespec::New, as protoc wrote it in game_completed_respec.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "game_completed_respec.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::CompletedRespec::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  respec_details_ = NULL;
  character_details_ = NULL;
  inventory_state_ = NULL;
  skill_state_ = NULL;
  game_context_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::CompletedRespec::CompletedRespec()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.CompletedRespec)
}

// 0x0000000140D681A0
Blizzard::Telemetry::Fenway::Client::CompletedRespec* Blizzard::Telemetry::Fenway::Client::CompletedRespec::New() const {
  return new CompletedRespec;
}
