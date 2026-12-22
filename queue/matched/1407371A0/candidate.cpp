// Blizzard::Telemetry::Fenway::Client::ItemTransmogrified::SerializeWithCachedSizesToArray, as protoc wrote it in item_transmogrified.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "item_transmogrified.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "item_transmogrified.ltcg.h"

// 0x00000001407371A0
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::ItemTransmogrified::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.ItemTransmogrified)
  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
  if (has_user_data()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->user_data(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 2;
  if (has_game_context()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->game_context(), target);
  }

  // repeated .Blizzard.Telemetry.Fenway.Client.ItemDetails input_items = 3;
  for (int i = 0; i < this->input_items_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        3, this->input_items(i), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.ItemDetails output_item = 4;
  if (has_output_item()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        4, this->output_item(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.ItemTransmogrified)
  return target;
}
