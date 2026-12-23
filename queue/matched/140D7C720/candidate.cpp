// Blizzard::Telemetry::Fenway::Client::PerformanceDecreaseUpdate::SerializeWithCachedSizesToArray, as protoc wrote it in performance_decrease_update.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Bool
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_UInt32
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "performance_decrease_update.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "performance_decrease_update.ltcg.h"

// 0x0000000140D7C720
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::PerformanceDecreaseUpdate::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.PerformanceDecreaseUpdate)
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

  // optional .Blizzard.Telemetry.Fenway.Client.GraphicsSettings graphics_settings = 5;
  if (has_graphics_settings()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        5, this->graphics_settings(), target);
  }

  // optional bool recovered = 6;
  if (has_recovered()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(6, this->recovered(), target);
  }

  // optional bool window_minimized = 7;
  if (has_window_minimized()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(7, this->window_minimized(), target);
  }

  // optional bool window_focus_dropped = 8;
  if (has_window_focus_dropped()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(8, this->window_focus_dropped(), target);
  }

  // optional uint64 hitch_duration_ms = 9;
  if (has_hitch_duration_ms()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(9, this->hitch_duration_ms(), target);
  }

  // optional float frame_rate_min = 10;
  if (has_frame_rate_min()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFloatToArray(10, this->frame_rate_min(), target);
  }

  // optional float frame_rate_max = 11;
  if (has_frame_rate_max()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFloatToArray(11, this->frame_rate_max(), target);
  }

  // optional float frame_rate_avg = 12;
  if (has_frame_rate_avg()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFloatToArray(12, this->frame_rate_avg(), target);
  }

  // optional float cpu_time_min = 13;
  if (has_cpu_time_min()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFloatToArray(13, this->cpu_time_min(), target);
  }

  // optional float cpu_time_max = 14;
  if (has_cpu_time_max()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFloatToArray(14, this->cpu_time_max(), target);
  }

  // optional float cpu_time_avg = 15;
  if (has_cpu_time_avg()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFloatToArray(15, this->cpu_time_avg(), target);
  }

  // optional float gpu_time_min = 16;
  if (has_gpu_time_min()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFloatToArray(16, this->gpu_time_min(), target);
  }

  // optional float gpu_time_max = 17;
  if (has_gpu_time_max()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFloatToArray(17, this->gpu_time_max(), target);
  }

  // optional float gpu_time_avg = 18;
  if (has_gpu_time_avg()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFloatToArray(18, this->gpu_time_avg(), target);
  }

  // optional uint64 vram_avg_used = 19;
  if (has_vram_avg_used()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(19, this->vram_avg_used(), target);
  }

  // optional uint64 vram_min_used = 20;
  if (has_vram_min_used()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(20, this->vram_min_used(), target);
  }

  // optional uint64 vram_max_used = 21;
  if (has_vram_max_used()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(21, this->vram_max_used(), target);
  }

  // optional uint64 vram_budget = 22;
  if (has_vram_budget()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(22, this->vram_budget(), target);
  }

  // optional uint64 vram_total = 23;
  if (has_vram_total()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(23, this->vram_total(), target);
  }

  // optional uint32 monsters_min_count = 24;
  if (has_monsters_min_count()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(24, this->monsters_min_count(), target);
  }

  // optional uint32 monsters_max_count = 25;
  if (has_monsters_max_count()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(25, this->monsters_max_count(), target);
  }

  // optional float monsters_avg_count = 26;
  if (has_monsters_avg_count()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFloatToArray(26, this->monsters_avg_count(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.PerformanceDecreaseUpdate)
  return target;
}
