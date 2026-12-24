// Blizzard::Telemetry::Fenway::Client::TradeTransactionCompleted::mutable_game_context, as protoc wrote it in item_trade_completed.pb.h
#define IBLIS_KEPT_TradeTransactionCompleted_game_context
#include "item_trade_completed.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140C06AD0
::Blizzard::Telemetry::Fenway::Client::GameContext* Blizzard::Telemetry::Fenway::Client::TradeTransactionCompleted::mutable_game_context() {
  set_has_game_context();
  if (game_context_ == NULL) game_context_ = new ::Blizzard::Telemetry::Fenway::Client::GameContext;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.TradeTransactionCompleted.game_context)
  return game_context_;
}
