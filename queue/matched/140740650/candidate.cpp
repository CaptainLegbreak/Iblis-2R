// Blizzard::Telemetry::Fenway::Client::GameContext::SerializeWithCachedSizesToArray, as protoc wrote it in common_game_context.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_KEPT_Bool
#define IBLIS_KEPT_UInt32
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "common_game_context.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "common_game_context.ltcg.h"

// common_game_context.pb.cc, inlined here by link-time code generation
__forceinline ::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::Level::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.Level)
  // optional uint32 id = 1;
  if (has_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(1, this->id(), target);
  }

  // optional string name = 2;
  if (has_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        2, this->name(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.Level)
  return target;
}

// 0x0000000140740650
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::GameContext::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.GameContext)
  // optional string game_type = 1;
  if (has_game_type()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        1, this->game_type(), target);
  }

  // optional string game_difficulty = 2;
  if (has_game_difficulty()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        2, this->game_difficulty(), target);
  }

  // optional bool is_expansion = 3 [deprecated = true];
  if (has_is_expansion()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(3, this->is_expansion(), target);
  }

  // optional bool is_ladder = 4;
  if (has_is_ladder()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(4, this->is_ladder(), target);
  }

  // optional bool completed_game = 5;
  if (has_completed_game()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(5, this->completed_game(), target);
  }

  // optional uint32 completing_act = 6;
  if (has_completing_act()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(6, this->completing_act(), target);
  }

  // optional string preset_name = 7;
  if (has_preset_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        7, this->preset_name(), target);
  }

  // optional bool in_frontend = 8;
  if (has_in_frontend()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(8, this->in_frontend(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.Level current_level = 9;
  if (has_current_level()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        9, this->current_level(), target);
  }

  // optional uint32 player_x = 10;
  if (has_player_x()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(10, this->player_x(), target);
  }

  // optional uint32 player_y = 11;
  if (has_player_y()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(11, this->player_y(), target);
  }

  // optional uint32 game_seed = 12;
  if (has_game_seed()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(12, this->game_seed(), target);
  }

  // optional string biome_name = 13;
  if (has_biome_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        13, this->biome_name(), target);
  }

  // optional uint32 game_version = 14;
  if (has_game_version()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(14, this->game_version(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.GameContext)
  return target;
}
