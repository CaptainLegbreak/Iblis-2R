// Blizzard::Telemetry::Fenway::Client::TradeTransactionCompleted::SerializeWithCachedSizesToArray, as protoc wrote it in item_trade_completed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "item_trade_completed.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::UserData>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::UserData& value, uint8* target);   // 0x00000001407131E0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x0000000140D7E4B0
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::TradeTransactionCompleted::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.TradeTransactionCompleted)
  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
  if (has_user_data()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->user_data(), target);
  }

  // repeated .Blizzard.Telemetry.Fenway.Client.Item current_player_item_offer = 2;
  for (int i = 0; i < this->current_player_item_offer_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->current_player_item_offer(i), target);
  }

  // repeated .Blizzard.Telemetry.Fenway.Client.Item other_player_offer = 3;
  for (int i = 0; i < this->other_player_offer_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        3, this->other_player_offer(i), target);
  }

  // optional uint64 current_player_gold_offer = 4;
  if (has_current_player_gold_offer()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(4, this->current_player_gold_offer(), target);
  }

  // optional uint64 other_player_gold_offer = 5;
  if (has_other_player_gold_offer()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(5, this->other_player_gold_offer(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 6;
  if (has_game_context()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        6, this->game_context(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.TradeTransactionCompleted)
  return target;
}
