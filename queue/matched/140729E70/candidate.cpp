// Blizzard::Telemetry::Fenway::Client::GameEnded_GameSessionDetails::New, as protoc wrote it in game_ended.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_ended.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::GameEnded_GameSessionDetails::SharedCtor() {
  _cached_size_ = 0;
  session_duration_ms_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::GameEnded_GameSessionDetails::GameEnded_GameSessionDetails()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.GameEnded.GameSessionDetails)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::GameEnded_GameSessionDetails::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::GameEnded_GameSessionDetails::~GameEnded_GameSessionDetails() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.GameEnded.GameSessionDetails)
  SharedDtor();
}

// 0x0000000140729E70
Blizzard::Telemetry::Fenway::Client::GameEnded_GameSessionDetails* Blizzard::Telemetry::Fenway::Client::GameEnded_GameSessionDetails::New() const {
  return new GameEnded_GameSessionDetails;
}
