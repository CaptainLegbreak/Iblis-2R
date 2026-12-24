// WireFormatLite::WriteMessageNoVirtualToArray<Blizzard::Telemetry::Fenway::Client::SkillState>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "common_skill_state.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "common_skill_state.ltcg.h"

__forceinline ::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::SkillState::SerializeWithCachedSizesToArray(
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

namespace google {
namespace protobuf {
namespace internal {

// 0x00000001406B5390
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::SkillState>(
    int field_number, const ::Blizzard::Telemetry::Fenway::Client::SkillState& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::Blizzard::Telemetry::Fenway::Client::SkillState::GetCachedSize(), target);
  return value.::Blizzard::Telemetry::Fenway::Client::SkillState
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
