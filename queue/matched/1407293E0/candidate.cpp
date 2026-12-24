// Blizzard::Telemetry::Fenway::Client::GameEnded::mutable_game_session_details, as protoc wrote it in game_ended.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_GameEnded_game_session_details
#include "game_ended.pb.h"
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

// 0x00000001407293E0
::Blizzard::Telemetry::Fenway::Client::GameEnded_GameSessionDetails* Blizzard::Telemetry::Fenway::Client::GameEnded::mutable_game_session_details() {
  set_has_game_session_details();
  if (game_session_details_ == NULL) game_session_details_ = new ::Blizzard::Telemetry::Fenway::Client::GameEnded_GameSessionDetails;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.GameEnded.game_session_details)
  return game_session_details_;
}
