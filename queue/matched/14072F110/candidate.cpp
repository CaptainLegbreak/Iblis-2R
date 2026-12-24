// Blizzard::Telemetry::Fenway::Client::PlayerDied::mutable_attacker_state, as protoc wrote it in game_player_died.pb.h
#define IBLIS_KEPT_PlayerDied_attacker_state
#include "game_player_died.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014072F110
::Blizzard::Telemetry::Fenway::Client::AttackerState* Blizzard::Telemetry::Fenway::Client::PlayerDied::mutable_attacker_state() {
  set_has_attacker_state();
  if (attacker_state_ == NULL) attacker_state_ = new ::Blizzard::Telemetry::Fenway::Client::AttackerState;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.PlayerDied.attacker_state)
  return attacker_state_;
}
