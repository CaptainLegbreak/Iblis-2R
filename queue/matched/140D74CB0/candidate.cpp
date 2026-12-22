// Blizzard::Telemetry::Fenway::Client::LevelLandmarkReached::SerializeWithCachedSizes, as protoc wrote it in game_level_landmark_reached.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_level_landmark_reached.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140D74CB0
void Blizzard::Telemetry::Fenway::Client::LevelLandmarkReached::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.LevelLandmarkReached)
  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
  if (has_user_data()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->user_data(), output);
  }

  // repeated .Blizzard.Telemetry.Fenway.Client.StatEntry stats = 2;
  for (int i = 0; i < this->stats_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->stats(i), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.InventoryState inventory_state = 3;
  if (has_inventory_state()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->inventory_state(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.SkillState skill_state = 4;
  if (has_skill_state()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->skill_state(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.CharacterDetails character_details = 5;
  if (has_character_details()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      5, this->character_details(), output);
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
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.LevelLandmarkReached)
}
