// Blizzard::Telemetry::Fenway::Client::ChangedInputMethod::mutable_game_context, as protoc wrote it in client_changed_input_method.pb.h
#define IBLIS_KEPT_ChangedInputMethod_game_context
#include "client_changed_input_method.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001404E5770
::Blizzard::Telemetry::Fenway::Client::GameContext* Blizzard::Telemetry::Fenway::Client::ChangedInputMethod::mutable_game_context() {
  set_has_game_context();
  if (game_context_ == NULL) game_context_ = new ::Blizzard::Telemetry::Fenway::Client::GameContext;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.ChangedInputMethod.game_context)
  return game_context_;
}
