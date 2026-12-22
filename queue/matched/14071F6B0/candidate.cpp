// Blizzard::Telemetry::Fenway::Client::D2RServiceDisconnect::SerializeWithCachedSizes, as protoc wrote it in network_d2rservices_disconnect.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "network_d2rservices_disconnect.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014071F6B0
void Blizzard::Telemetry::Fenway::Client::D2RServiceDisconnect::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.D2RServiceDisconnect)
  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
  if (has_user_data()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->user_data(), output);
  }

  // optional uint64 connection_duration_ms = 2;
  if (has_connection_duration_ms()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(2, this->connection_duration_ms(), output);
  }

  // optional uint64 error = 3;
  if (has_error()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(3, this->error(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.D2RServiceDisconnect)
}
