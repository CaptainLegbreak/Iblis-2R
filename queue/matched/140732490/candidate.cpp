// Blizzard::Telemetry::Fenway::Client::ItemChronicleAdded::SerializeWithCachedSizes, as protoc wrote it in item_chronicle_added.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_chronicle_added.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140732490
void Blizzard::Telemetry::Fenway::Client::ItemChronicleAdded::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.ItemChronicleAdded)
  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
  if (has_user_data()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->user_data(), output);
  }

  // optional uint32 entry_id = 2;
  if (has_entry_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(2, this->entry_id(), output);
  }

  // optional string entry_type = 3;
  if (has_entry_type()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->entry_type(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 4;
  if (has_game_context()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->game_context(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.ItemChronicleAdded)
}
