// Blizzard::Telemetry::Fenway::Client::CharacterDetails::SerializeWithCachedSizesToArray, as protoc wrote it in common_character_details.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_KEPT_Bool
#include "common_character_details.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014073DEB0
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::CharacterDetails::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.CharacterDetails)
  // optional string character_id = 1;
  if (has_character_id()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        1, this->character_id(), target);
  }

  // optional string character_class = 2;
  if (has_character_class()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        2, this->character_class(), target);
  }

  // optional bool is_online = 3;
  if (has_is_online()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(3, this->is_online(), target);
  }

  // optional bool is_hardcore = 4;
  if (has_is_hardcore()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(4, this->is_hardcore(), target);
  }

  // optional string character_name = 5;
  if (has_character_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        5, this->character_name(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.CharacterDetails)
  return target;
}
