// Blizzard::Telemetry::Fenway::Client::ItemTransmogrified::SerializeWithCachedSizes, as protoc wrote it in item_transmogrified.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_transmogrified.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140736F30
void Blizzard::Telemetry::Fenway::Client::ItemTransmogrified::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.ItemTransmogrified)
  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
  if (has_user_data()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->user_data(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 2;
  if (has_game_context()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->game_context(), output);
  }

  // repeated .Blizzard.Telemetry.Fenway.Client.ItemDetails input_items = 3;
  for (int i = 0; i < this->input_items_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->input_items(i), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.ItemDetails output_item = 4;
  if (has_output_item()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->output_item(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.ItemTransmogrified)
}
