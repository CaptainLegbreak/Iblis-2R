// Blizzard::Telemetry::Fenway::Client::LoadingScreenUpdated::SerializeWithCachedSizes, as protoc wrote it in client_loading_screen_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_loading_screen_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014072C180
void Blizzard::Telemetry::Fenway::Client::LoadingScreenUpdated::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.LoadingScreenUpdated)
  // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 1;
  if (has_game_context()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->game_context(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.CpuDetails cpu_details = 2;
  if (has_cpu_details()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->cpu_details(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GpuDetails gpu_details = 3;
  if (has_gpu_details()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->gpu_details(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.MemoryDetails memory_details = 4;
  if (has_memory_details()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->memory_details(), output);
  }

  // optional uint64 loading_screen_duration_ms = 5;
  if (has_loading_screen_duration_ms()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(5, this->loading_screen_duration_ms(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.LoadingScreenUpdated)
}
