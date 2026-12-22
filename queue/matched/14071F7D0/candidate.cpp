// Blizzard::Telemetry::Fenway::Client::D2RServiceDisconnect::SerializeWithCachedSizesToArray, as protoc wrote it in network_d2rservices_disconnect.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "network_d2rservices_disconnect.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "network_d2rservices_disconnect.ltcg.h"

// 0x000000014071F7D0
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::D2RServiceDisconnect::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.D2RServiceDisconnect)
  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
  if (has_user_data()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->user_data(), target);
  }

  // optional uint64 connection_duration_ms = 2;
  if (has_connection_duration_ms()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(2, this->connection_duration_ms(), target);
  }

  // optional uint64 error = 3;
  if (has_error()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(3, this->error(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.D2RServiceDisconnect)
  return target;
}
