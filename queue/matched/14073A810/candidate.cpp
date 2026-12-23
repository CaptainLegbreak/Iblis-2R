// Blizzard::Telemetry::Fenway::Client::ItemBought::SerializeWithCachedSizesToArray, as protoc wrote it in item_bought.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_Bool
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "item_bought.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "item_bought.ltcg.h"

// 0x000000014073A810
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::ItemBought::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.ItemBought)
  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
  if (has_user_data()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->user_data(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.ItemDetails item_details = 2;
  if (has_item_details()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->item_details(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 3;
  if (has_game_context()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        3, this->game_context(), target);
  }

  // optional uint64 purchase_price = 4;
  if (has_purchase_price()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(4, this->purchase_price(), target);
  }

  // optional bool gamble = 5;
  if (has_gamble()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(5, this->gamble(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.ItemBought)
  return target;
}
