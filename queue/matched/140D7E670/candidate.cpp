// Blizzard::Telemetry::Fenway::Client::TradeTransactionCompleted::ByteSize, as protoc wrote it in item_trade_completed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "item_trade_completed.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "item_trade_completed.ltcg.h"

// 0x0000000140D7E670
int Blizzard::Telemetry::Fenway::Client::TradeTransactionCompleted::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // read once here, as the image does (LTCG); protoc has this->x() below
    const TradeTransactionCompleted* default_instance = default_instance_;
    // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
    if (has_user_data()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (user_data_ != NULL ? *user_data_ : *default_instance->user_data_));
    }

    // optional uint64 current_player_gold_offer = 4;
    if (has_current_player_gold_offer()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->current_player_gold_offer());
    }

    // optional uint64 other_player_gold_offer = 5;
    if (has_other_player_gold_offer()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->other_player_gold_offer());
    }

    // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 6;
    if (has_game_context()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (game_context_ != NULL ? *game_context_ : *default_instance->game_context_));
    }

  }
  // repeated .Blizzard.Telemetry.Fenway.Client.Item current_player_item_offer = 2;
  total_size += 1 * this->current_player_item_offer_size();
  for (int i = 0; i < this->current_player_item_offer_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->current_player_item_offer(i));
  }

  // repeated .Blizzard.Telemetry.Fenway.Client.Item other_player_offer = 3;
  total_size += 1 * this->other_player_offer_size();
  for (int i = 0; i < this->other_player_offer_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->other_player_offer(i));
  }

  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
