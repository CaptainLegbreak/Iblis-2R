// Blizzard::Telemetry::Fenway::Client::Skill::SerializeWithCachedSizesToArray, as protoc wrote it in common_skill_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_String
#include "common_skill_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140759B20
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::Skill::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.Skill)
  // optional int32 skill_type = 1;
  if (has_skill_type()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(1, this->skill_type(), target);
  }

  // optional int64 skill_level = 2;
  if (has_skill_level()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt64ToArray(2, this->skill_level(), target);
  }

  // optional string skill_name = 3;
  if (has_skill_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        3, this->skill_name(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.Skill)
  return target;
}
