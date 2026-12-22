// Blizzard::Telemetry::Fenway::Client::GameContext::SerializeWithCachedSizes, as protoc wrote it in common_game_context.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_game_context.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001407403A0
void Blizzard::Telemetry::Fenway::Client::GameContext::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.GameContext)
  // optional string game_type = 1;
  if (has_game_type()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->game_type(), output);
  }

  // optional string game_difficulty = 2;
  if (has_game_difficulty()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->game_difficulty(), output);
  }

  // optional bool is_expansion = 3 [deprecated = true];
  if (has_is_expansion()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(3, this->is_expansion(), output);
  }

  // optional bool is_ladder = 4;
  if (has_is_ladder()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(4, this->is_ladder(), output);
  }

  // optional bool completed_game = 5;
  if (has_completed_game()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(5, this->completed_game(), output);
  }

  // optional uint32 completing_act = 6;
  if (has_completing_act()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(6, this->completing_act(), output);
  }

  // optional string preset_name = 7;
  if (has_preset_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      7, this->preset_name(), output);
  }

  // optional bool in_frontend = 8;
  if (has_in_frontend()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(8, this->in_frontend(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.Level current_level = 9;
  if (has_current_level()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      9, this->current_level(), output);
  }

  // optional uint32 player_x = 10;
  if (has_player_x()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(10, this->player_x(), output);
  }

  // optional uint32 player_y = 11;
  if (has_player_y()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(11, this->player_y(), output);
  }

  // optional uint32 game_seed = 12;
  if (has_game_seed()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(12, this->game_seed(), output);
  }

  // optional string biome_name = 13;
  if (has_biome_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      13, this->biome_name(), output);
  }

  // optional uint32 game_version = 14;
  if (has_game_version()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(14, this->game_version(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.GameContext)
}
