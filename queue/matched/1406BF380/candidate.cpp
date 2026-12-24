// Blizzard::Telemetry::Fenway::Client::PlayerDied::mutable_player_death_details, as protoc wrote it in game_player_died.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_PlayerDied_player_death_details
#include "game_player_died.pb.h"
#include "game_player_died.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::PlayerDied_PlayerDeathDetails::SharedCtor() {
  _cached_size_ = 0;
  total_gold_lost_ = GOOGLE_LONGLONG(0);
  experience_lost_ = GOOGLE_LONGLONG(0);
  permanent_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::PlayerDied_PlayerDeathDetails::PlayerDied_PlayerDeathDetails()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.PlayerDied.PlayerDeathDetails)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::PlayerDied_PlayerDeathDetails::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::PlayerDied_PlayerDeathDetails::~PlayerDied_PlayerDeathDetails() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.PlayerDied.PlayerDeathDetails)
  SharedDtor();
}

// 0x00000001406BF380
::Blizzard::Telemetry::Fenway::Client::PlayerDied_PlayerDeathDetails* Blizzard::Telemetry::Fenway::Client::PlayerDied::mutable_player_death_details() {
  set_has_player_death_details();
  if (player_death_details_ == NULL) player_death_details_ = new ::Blizzard::Telemetry::Fenway::Client::PlayerDied_PlayerDeathDetails;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.PlayerDied.player_death_details)
  return player_death_details_;
}
