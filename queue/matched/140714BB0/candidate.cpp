// Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext::SerializeWithCachedSizesToArray, as protoc wrote it in client_game_closed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_String
#include "client_game_closed.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140714BB0
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.GameClientClosed.ClosingContext)
  // optional uint64 closed_at = 1;
  if (has_closed_at()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(1, this->closed_at(), target);
  }

  // optional uint64 duration_open_ms = 2;
  if (has_duration_open_ms()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(2, this->duration_open_ms(), target);
  }

  // optional string location_closed_from = 3;
  if (has_location_closed_from()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        3, this->location_closed_from(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.GameClientClosed.ClosingContext)
  return target;
}
