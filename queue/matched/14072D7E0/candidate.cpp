// Blizzard::Telemetry::Fenway::Client::BossKilled_BossDetails::SerializeWithCachedSizes, as protoc wrote it in game_boss_killed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_boss_killed.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014072D7E0
void Blizzard::Telemetry::Fenway::Client::BossKilled_BossDetails::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.BossKilled.BossDetails)
  // optional uint64 fight_duration_ms = 1;
  if (has_fight_duration_ms()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(1, this->fight_duration_ms(), output);
  }

  // optional string boss_name = 2;
  if (has_boss_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->boss_name(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.BossKilled.BossDetails)
}
