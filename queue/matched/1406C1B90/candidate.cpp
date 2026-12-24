// Blizzard::Telemetry::Fenway::Client::ItemChronicleAdded::mutable_game_context, as protoc wrote it in item_chronicle_added.pb.h
#define IBLIS_KEPT_ItemChronicleAdded_game_context
#include "item_chronicle_added.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001406C1B90
::Blizzard::Telemetry::Fenway::Client::GameContext* Blizzard::Telemetry::Fenway::Client::ItemChronicleAdded::mutable_game_context() {
  set_has_game_context();
  if (game_context_ == NULL) game_context_ = new ::Blizzard::Telemetry::Fenway::Client::GameContext;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.ItemChronicleAdded.game_context)
  return game_context_;
}
