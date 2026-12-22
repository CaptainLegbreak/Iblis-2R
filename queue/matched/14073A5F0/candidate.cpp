// Blizzard::Telemetry::Fenway::Client::ItemBought::SerializeWithCachedSizes, as protoc wrote it in item_bought.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_bought.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014073A5F0
void Blizzard::Telemetry::Fenway::Client::ItemBought::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.ItemBought)
  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
  if (has_user_data()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->user_data(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.ItemDetails item_details = 2;
  if (has_item_details()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->item_details(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 3;
  if (has_game_context()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->game_context(), output);
  }

  // optional uint64 purchase_price = 4;
  if (has_purchase_price()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(4, this->purchase_price(), output);
  }

  // optional bool gamble = 5;
  if (has_gamble()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(5, this->gamble(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.ItemBought)
}
