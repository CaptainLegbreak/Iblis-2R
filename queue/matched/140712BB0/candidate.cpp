// Blizzard::Telemetry::Fenway::Client::BGSLoginAttempt::SerializeWithCachedSizesToArray, as protoc wrote it in network_bgs_login_attempt.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "network_bgs_login_attempt.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "network_bgs_login_attempt.ltcg.h"

// 0x0000000140712BB0
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::BGSLoginAttempt::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.BGSLoginAttempt)
  // optional uint64 attempt_duration_ms = 1;
  if (has_attempt_duration_ms()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(1, this->attempt_duration_ms(), target);
  }

  // optional uint64 time_since_last_attempt_ms = 2;
  if (has_time_since_last_attempt_ms()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(2, this->time_since_last_attempt_ms(), target);
  }

  // optional uint64 error = 3;
  if (has_error()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(3, this->error(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 4;
  if (has_user_data()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        4, this->user_data(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.BGSLoginAttempt)
  return target;
}
