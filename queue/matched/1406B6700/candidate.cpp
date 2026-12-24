// Blizzard::Telemetry::Fenway::Client::ActUpdated_ActSessionDetails::SerializeWithCachedSizesToArray, as protoc wrote it in game_act_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_Bool
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "game_act_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "game_act_updated.ltcg.h"

// 0x00000001406B6700
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::ActUpdated_ActSessionDetails::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.ActUpdated.ActSessionDetails)
  // optional uint64 session_duration_ms = 1;
  if (has_session_duration_ms()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(1, this->session_duration_ms(), target);
  }

  // optional bool completed = 2;
  if (has_completed()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(2, this->completed(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.ActUpdated.ActSessionDetails)
  return target;
}
