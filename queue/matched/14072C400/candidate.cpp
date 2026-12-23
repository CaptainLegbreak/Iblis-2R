// Blizzard::Telemetry::Fenway::Client::LoadingScreenUpdated::SerializeWithCachedSizesToArray, as protoc wrote it in client_loading_screen_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt64
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "client_loading_screen_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "client_loading_screen_updated.ltcg.h"

// 0x000000014072C400
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::LoadingScreenUpdated::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.LoadingScreenUpdated)
  // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 1;
  if (has_game_context()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->game_context(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.CpuDetails cpu_details = 2;
  if (has_cpu_details()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->cpu_details(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GpuDetails gpu_details = 3;
  if (has_gpu_details()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        3, this->gpu_details(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.MemoryDetails memory_details = 4;
  if (has_memory_details()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        4, this->memory_details(), target);
  }

  // optional uint64 loading_screen_duration_ms = 5;
  if (has_loading_screen_duration_ms()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(5, this->loading_screen_duration_ms(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.LoadingScreenUpdated)
  return target;
}
