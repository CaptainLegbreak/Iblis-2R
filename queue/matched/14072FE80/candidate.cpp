// Blizzard::Telemetry::Fenway::Client::PlayerDied_PlayerDeathDetails::SerializeWithCachedSizesToArray, as protoc wrote it in game_player_died.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_Bool
#include "game_player_died.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014072FE80
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::PlayerDied_PlayerDeathDetails::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.PlayerDied.PlayerDeathDetails)
  // optional int64 total_gold_lost = 1;
  if (has_total_gold_lost()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt64ToArray(1, this->total_gold_lost(), target);
  }

  // optional int64 experience_lost = 2;
  if (has_experience_lost()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt64ToArray(2, this->experience_lost(), target);
  }

  // optional bool permanent = 3;
  if (has_permanent()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(3, this->permanent(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.PlayerDied.PlayerDeathDetails)
  return target;
}
