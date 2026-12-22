// Blizzard::Telemetry::Fenway::Client::CharacterDetails::SerializeWithCachedSizes, as protoc wrote it in common_character_details.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_character_details.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014073DDB0
void Blizzard::Telemetry::Fenway::Client::CharacterDetails::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.CharacterDetails)
  // optional string character_id = 1;
  if (has_character_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->character_id(), output);
  }

  // optional string character_class = 2;
  if (has_character_class()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->character_class(), output);
  }

  // optional bool is_online = 3;
  if (has_is_online()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(3, this->is_online(), output);
  }

  // optional bool is_hardcore = 4;
  if (has_is_hardcore()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(4, this->is_hardcore(), output);
  }

  // optional string character_name = 5;
  if (has_character_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      5, this->character_name(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.CharacterDetails)
}
