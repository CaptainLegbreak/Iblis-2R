// Blizzard::Telemetry::Fenway::Client::LobbyActivityChanged::SerializeWithCachedSizes, as protoc wrote it in frontend_lobby_activity_changed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "frontend_lobby_activity_changed.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140D73EF0
void Blizzard::Telemetry::Fenway::Client::LobbyActivityChanged::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.LobbyActivityChanged)
  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
  if (has_user_data()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->user_data(), output);
  }

  // optional uint64 duration_spent_ms = 2;
  if (has_duration_spent_ms()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(2, this->duration_spent_ms(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.LobbyActivityChanged)
}
