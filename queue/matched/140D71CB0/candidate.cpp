// Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails::SerializeWithCachedSizes, as protoc wrote it in game_skill_point_used.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_skill_point_used.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140D71CB0
void Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.SkillPointUsed.SkillUpdateDetails)
  // optional .Blizzard.Telemetry.Fenway.Client.Skill updated_skill = 1;
  if (has_updated_skill()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->updated_skill(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.SkillPointUsed.SkillUpdateDetails)
}
