// Blizzard::Telemetry::Fenway::Client::PlayerDied_PlayerDeathDetails::SerializeWithCachedSizes, as protoc wrote it in game_player_died.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_player_died.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014072FDC0
void Blizzard::Telemetry::Fenway::Client::PlayerDied_PlayerDeathDetails::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.PlayerDied.PlayerDeathDetails)
  // optional int64 total_gold_lost = 1;
  if (has_total_gold_lost()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt64(1, this->total_gold_lost(), output);
  }

  // optional int64 experience_lost = 2;
  if (has_experience_lost()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt64(2, this->experience_lost(), output);
  }

  // optional bool permanent = 3;
  if (has_permanent()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(3, this->permanent(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.PlayerDied.PlayerDeathDetails)
}
