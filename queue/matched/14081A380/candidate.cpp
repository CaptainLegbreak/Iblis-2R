// Blizzard::Telemetry::MessageOptions::SerializeWithCachedSizesToArray, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Bool
#define IBLIS_KEPT_String
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "telemetry_extensions.ltcg.h"

// 0x000000014081A380
::google::protobuf::uint8* Blizzard::Telemetry::MessageOptions::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.MessageOptions)
  // optional bool realtime = 100;
  if (has_realtime()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(100, this->realtime(), target);
  }

  // optional bool longterm = 150;
  if (has_longterm()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(150, this->longterm(), target);
  }

  // optional bool metric_set = 200;
  if (has_metric_set()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(200, this->metric_set(), target);
  }

  // optional bool metric = 201;
  if (has_metric()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(201, this->metric(), target);
  }

  // optional bool entity_time_series = 301;
  if (has_entity_time_series()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(301, this->entity_time_series(), target);
  }

  // optional bool logging = 401;
  if (has_logging()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(401, this->logging(), target);
  }

  // optional string attribution = 501;
  if (has_attribution()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        501, this->attribution(), target);
  }

  // optional string crm = 601;
  if (has_crm()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        601, this->crm(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.MessageOptions)
  return target;
}
