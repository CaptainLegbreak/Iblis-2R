// Blizzard::Telemetry::Fenway::Client::LevelLandmarkReached::SerializeWithCachedSizesToArray, as protoc wrote it in game_level_landmark_reached.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "game_level_landmark_reached.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "game_level_landmark_reached.ltcg.h"

// 0x0000000140D75020
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::LevelLandmarkReached::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.LevelLandmarkReached)
  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
  if (has_user_data()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->user_data(), target);
  }

  // repeated .Blizzard.Telemetry.Fenway.Client.StatEntry stats = 2;
  for (int i = 0; i < this->stats_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->stats(i), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.InventoryState inventory_state = 3;
  if (has_inventory_state()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        3, this->inventory_state(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.SkillState skill_state = 4;
  if (has_skill_state()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        4, this->skill_state(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.CharacterDetails character_details = 5;
  if (has_character_details()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        5, this->character_details(), target);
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
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.LevelLandmarkReached)
  return target;
}
