// Blizzard::Telemetry::Fenway::Client::GameClientOpened_OpeningContext::SerializeWithCachedSizesToArray, as protoc wrote it in client_game_opened.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt64
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "client_game_opened.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "client_game_opened.ltcg.h"

// 0x000000014071A940
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::GameClientOpened_OpeningContext::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.GameClientOpened.OpeningContext)
  // optional uint64 opened_at_timestamp = 1;
  if (has_opened_at_timestamp()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(1, this->opened_at_timestamp(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.GameClientOpened.OpeningContext)
  return target;
}
