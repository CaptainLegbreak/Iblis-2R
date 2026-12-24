// Blizzard::Telemetry::Fenway::Client::LoadingScreenUpdated::mutable_game_context, as protoc wrote it in client_loading_screen_updated.pb.h
#define IBLIS_KEPT_LoadingScreenUpdated_game_context
#include "client_loading_screen_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001406BB6E0
::Blizzard::Telemetry::Fenway::Client::GameContext* Blizzard::Telemetry::Fenway::Client::LoadingScreenUpdated::mutable_game_context() {
  set_has_game_context();
  if (game_context_ == NULL) game_context_ = new ::Blizzard::Telemetry::Fenway::Client::GameContext;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.LoadingScreenUpdated.game_context)
  return game_context_;
}
