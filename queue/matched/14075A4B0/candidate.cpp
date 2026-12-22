// Blizzard::Telemetry::Fenway::Client::SkillState::SerializeWithCachedSizesToArray, as protoc wrote it in common_skill_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "common_skill_state.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "common_skill_state.ltcg.h"

// 0x000000014075A4B0
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::SkillState::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.SkillState)
  // optional uint64 skill_points_used = 1;
  if (has_skill_points_used()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(1, this->skill_points_used(), target);
  }

  // optional uint64 skill_points_available = 2;
  if (has_skill_points_available()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(2, this->skill_points_available(), target);
  }

  // repeated .Blizzard.Telemetry.Fenway.Client.Skill skills = 3;
  for (int i = 0; i < this->skills_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        3, this->skills(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.SkillState)
  return target;
}
