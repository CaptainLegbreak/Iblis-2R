// Blizzard::Telemetry::Fenway::Client::TradeTransactionCompleted::SerializeWithCachedSizes, as protoc wrote it in item_trade_completed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_trade_completed.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140D7E1E0
void Blizzard::Telemetry::Fenway::Client::TradeTransactionCompleted::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.TradeTransactionCompleted)
  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
  if (has_user_data()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->user_data(), output);
  }

  // repeated .Blizzard.Telemetry.Fenway.Client.Item current_player_item_offer = 2;
  for (int i = 0; i < this->current_player_item_offer_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->current_player_item_offer(i), output);
  }

  // repeated .Blizzard.Telemetry.Fenway.Client.Item other_player_offer = 3;
  for (int i = 0; i < this->other_player_offer_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->other_player_offer(i), output);
  }

  // optional uint64 current_player_gold_offer = 4;
  if (has_current_player_gold_offer()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(4, this->current_player_gold_offer(), output);
  }

  // optional uint64 other_player_gold_offer = 5;
  if (has_other_player_gold_offer()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(5, this->other_player_gold_offer(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 6;
  if (has_game_context()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      6, this->game_context(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.TradeTransactionCompleted)
}
