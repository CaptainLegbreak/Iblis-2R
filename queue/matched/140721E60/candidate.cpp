// Blizzard::Telemetry::Fenway::Client::ActUpdated::mutable_game_context, as protoc wrote it in game_act_updated.pb.h
#define IBLIS_KEPT_ActUpdated_game_context
#include "game_act_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140721E60
::Blizzard::Telemetry::Fenway::Client::GameContext* Blizzard::Telemetry::Fenway::Client::ActUpdated::mutable_game_context() {
  set_has_game_context();
  if (game_context_ == NULL) game_context_ = new ::Blizzard::Telemetry::Fenway::Client::GameContext;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.ActUpdated.game_context)
  return game_context_;
}
