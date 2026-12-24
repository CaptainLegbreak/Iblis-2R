// Blizzard::Telemetry::LogMessageOptions::SerializeWithCachedSizesToArray, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_KEPT_Bool
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "telemetry_extensions.ltcg.h"

// 0x00000001407A9AC0
::google::protobuf::uint8* Blizzard::Telemetry::LogMessageOptions::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.LogMessageOptions)
  // optional string grok = 1;
  if (has_grok()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        1, this->grok(), target);
  }

  // optional bool is_json = 2;
  if (has_is_json()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(2, this->is_json(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.LogMessageOptions)
  return target;
}
