// Blizzard::Telemetry::FieldOptions::SerializeWithCachedSizesToArray, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_KEPT_Bool
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014081B730
::google::protobuf::uint8* Blizzard::Telemetry::FieldOptions::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.FieldOptions)
  // optional string mapped_type = 1;
  if (has_mapped_type()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        1, this->mapped_type(), target);
  }

  // optional string elastic_analyzer = 100;
  if (has_elastic_analyzer()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        100, this->elastic_analyzer(), target);
  }

  // optional bool realtime = 200;
  if (has_realtime()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(200, this->realtime(), target);
  }

  // optional string elastic_path_move = 300;
  if (has_elastic_path_move()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        300, this->elastic_path_move(), target);
  }

  // optional string crm_field_name = 400;
  if (has_crm_field_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        400, this->crm_field_name(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.FieldOptions)
  return target;
}
