// Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails::SerializeWithCachedSizesToArray, as protoc wrote it in game_skill_point_used.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "game_skill_point_used.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "game_skill_point_used.ltcg.h"

// 0x0000000140D71D80
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.SkillPointUsed.SkillUpdateDetails)
  // optional .Blizzard.Telemetry.Fenway.Client.Skill updated_skill = 1;
  if (has_updated_skill()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->updated_skill(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.SkillPointUsed.SkillUpdateDetails)
  return target;
}
