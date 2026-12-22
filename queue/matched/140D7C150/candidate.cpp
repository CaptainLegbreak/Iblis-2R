// Blizzard::Telemetry::Fenway::Client::PerformanceDecreaseUpdate::SerializeWithCachedSizes, as protoc wrote it in performance_decrease_update.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "performance_decrease_update.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140D7C150
void Blizzard::Telemetry::Fenway::Client::PerformanceDecreaseUpdate::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.PerformanceDecreaseUpdate)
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

  // optional .Blizzard.Telemetry.Fenway.Client.GraphicsSettings graphics_settings = 5;
  if (has_graphics_settings()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      5, this->graphics_settings(), output);
  }

  // optional bool recovered = 6;
  if (has_recovered()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(6, this->recovered(), output);
  }

  // optional bool window_minimized = 7;
  if (has_window_minimized()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(7, this->window_minimized(), output);
  }

  // optional bool window_focus_dropped = 8;
  if (has_window_focus_dropped()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(8, this->window_focus_dropped(), output);
  }

  // optional uint64 hitch_duration_ms = 9;
  if (has_hitch_duration_ms()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(9, this->hitch_duration_ms(), output);
  }

  // optional float frame_rate_min = 10;
  if (has_frame_rate_min()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(10, this->frame_rate_min(), output);
  }

  // optional float frame_rate_max = 11;
  if (has_frame_rate_max()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(11, this->frame_rate_max(), output);
  }

  // optional float frame_rate_avg = 12;
  if (has_frame_rate_avg()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(12, this->frame_rate_avg(), output);
  }

  // optional float cpu_time_min = 13;
  if (has_cpu_time_min()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(13, this->cpu_time_min(), output);
  }

  // optional float cpu_time_max = 14;
  if (has_cpu_time_max()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(14, this->cpu_time_max(), output);
  }

  // optional float cpu_time_avg = 15;
  if (has_cpu_time_avg()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(15, this->cpu_time_avg(), output);
  }

  // optional float gpu_time_min = 16;
  if (has_gpu_time_min()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(16, this->gpu_time_min(), output);
  }

  // optional float gpu_time_max = 17;
  if (has_gpu_time_max()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(17, this->gpu_time_max(), output);
  }

  // optional float gpu_time_avg = 18;
  if (has_gpu_time_avg()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(18, this->gpu_time_avg(), output);
  }

  // optional uint64 vram_avg_used = 19;
  if (has_vram_avg_used()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(19, this->vram_avg_used(), output);
  }

  // optional uint64 vram_min_used = 20;
  if (has_vram_min_used()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(20, this->vram_min_used(), output);
  }

  // optional uint64 vram_max_used = 21;
  if (has_vram_max_used()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(21, this->vram_max_used(), output);
  }

  // optional uint64 vram_budget = 22;
  if (has_vram_budget()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(22, this->vram_budget(), output);
  }

  // optional uint64 vram_total = 23;
  if (has_vram_total()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(23, this->vram_total(), output);
  }

  // optional uint32 monsters_min_count = 24;
  if (has_monsters_min_count()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(24, this->monsters_min_count(), output);
  }

  // optional uint32 monsters_max_count = 25;
  if (has_monsters_max_count()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(25, this->monsters_max_count(), output);
  }

  // optional float monsters_avg_count = 26;
  if (has_monsters_avg_count()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(26, this->monsters_avg_count(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.PerformanceDecreaseUpdate)
}
