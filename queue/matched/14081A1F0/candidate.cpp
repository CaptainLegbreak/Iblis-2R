// Blizzard::Telemetry::MessageOptions::SerializeWithCachedSizes, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014081A1F0
void Blizzard::Telemetry::MessageOptions::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.MessageOptions)
  // optional bool realtime = 100;
  if (has_realtime()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(100, this->realtime(), output);
  }

  // optional bool longterm = 150;
  if (has_longterm()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(150, this->longterm(), output);
  }

  // optional bool metric_set = 200;
  if (has_metric_set()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(200, this->metric_set(), output);
  }

  // optional bool metric = 201;
  if (has_metric()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(201, this->metric(), output);
  }

  // optional bool entity_time_series = 301;
  if (has_entity_time_series()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(301, this->entity_time_series(), output);
  }

  // optional bool logging = 401;
  if (has_logging()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(401, this->logging(), output);
  }

  // optional string attribution = 501;
  if (has_attribution()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      501, this->attribution(), output);
  }

  // optional string crm = 601;
  if (has_crm()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      601, this->crm(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.MessageOptions)
}
