// Blizzard::Telemetry::Fenway::Client::Skill::SerializeWithCachedSizes, as protoc wrote it in common_skill_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_skill_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140759A60
void Blizzard::Telemetry::Fenway::Client::Skill::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.Skill)
  // optional int32 skill_type = 1;
  if (has_skill_type()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(1, this->skill_type(), output);
  }

  // optional int64 skill_level = 2;
  if (has_skill_level()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt64(2, this->skill_level(), output);
  }

  // optional string skill_name = 3;
  if (has_skill_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->skill_name(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.Skill)
}
