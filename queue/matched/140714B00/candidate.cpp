// Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext::SerializeWithCachedSizes, as protoc wrote it in client_game_closed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_game_closed.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140714B00
void Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.GameClientClosed.ClosingContext)
  // optional uint64 closed_at = 1;
  if (has_closed_at()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(1, this->closed_at(), output);
  }

  // optional uint64 duration_open_ms = 2;
  if (has_duration_open_ms()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(2, this->duration_open_ms(), output);
  }

  // optional string location_closed_from = 3;
  if (has_location_closed_from()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->location_closed_from(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.GameClientClosed.ClosingContext)
}
