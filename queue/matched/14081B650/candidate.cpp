// Blizzard::Telemetry::FieldOptions::SerializeWithCachedSizes, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014081B650
void Blizzard::Telemetry::FieldOptions::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.FieldOptions)
  // optional string mapped_type = 1;
  if (has_mapped_type()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->mapped_type(), output);
  }

  // optional string elastic_analyzer = 100;
  if (has_elastic_analyzer()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      100, this->elastic_analyzer(), output);
  }

  // optional bool realtime = 200;
  if (has_realtime()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(200, this->realtime(), output);
  }

  // optional string elastic_path_move = 300;
  if (has_elastic_path_move()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      300, this->elastic_path_move(), output);
  }

  // optional string crm_field_name = 400;
  if (has_crm_field_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      400, this->crm_field_name(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.FieldOptions)
}
