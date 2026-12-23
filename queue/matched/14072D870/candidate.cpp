// Blizzard::Telemetry::Fenway::Client::BossKilled_BossDetails::SerializeWithCachedSizesToArray, as protoc wrote it in game_boss_killed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_String
#include "game_boss_killed.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014072D870
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::BossKilled_BossDetails::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.BossKilled.BossDetails)
  // optional uint64 fight_duration_ms = 1;
  if (has_fight_duration_ms()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(1, this->fight_duration_ms(), target);
  }

  // optional string boss_name = 2;
  if (has_boss_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        2, this->boss_name(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.BossKilled.BossDetails)
  return target;
}
