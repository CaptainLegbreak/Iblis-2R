// Blizzard::Telemetry::Fenway::Client::PerformanceDecreaseUpdate::ByteSize, as protoc wrote it in performance_decrease_update.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "performance_decrease_update.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::Blizzard::Telemetry::Fenway::Client::MemoryDetails>(const ::Blizzard::Telemetry::Fenway::Client::MemoryDetails& value);   // 0x00000001407185E0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x0000000140D7CC10
int Blizzard::Telemetry::Fenway::Client::PerformanceDecreaseUpdate::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // read once here, as the image does (LTCG); protoc has this->x() below
    const PerformanceDecreaseUpdate* default_instance = default_instance_;
    // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 1;
    if (has_game_context()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (game_context_ != NULL ? *game_context_ : *default_instance->game_context_));
    }

    // optional .Blizzard.Telemetry.Fenway.Client.CpuDetails cpu_details = 2;
    if (has_cpu_details()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (cpu_details_ != NULL ? *cpu_details_ : *default_instance->cpu_details_));
    }

    // optional .Blizzard.Telemetry.Fenway.Client.GpuDetails gpu_details = 3;
    if (has_gpu_details()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (gpu_details_ != NULL ? *gpu_details_ : *default_instance->gpu_details_));
    }

    // optional .Blizzard.Telemetry.Fenway.Client.MemoryDetails memory_details = 4;
    if (has_memory_details()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (memory_details_ != NULL ? *memory_details_ : *default_instance->memory_details_));
    }

    // optional .Blizzard.Telemetry.Fenway.Client.GraphicsSettings graphics_settings = 5;
    if (has_graphics_settings()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (graphics_settings_ != NULL ? *graphics_settings_ : *default_instance->graphics_settings_));
    }

    // optional bool recovered = 6;
    if (has_recovered()) {
      total_size += 1 + 1;
    }

    // optional bool window_minimized = 7;
    if (has_window_minimized()) {
      total_size += 1 + 1;
    }

    // optional bool window_focus_dropped = 8;
    if (has_window_focus_dropped()) {
      total_size += 1 + 1;
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional uint64 hitch_duration_ms = 9;
    if (has_hitch_duration_ms()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->hitch_duration_ms());
    }

    // optional float frame_rate_min = 10;
    if (has_frame_rate_min()) {
      total_size += 1 + 4;
    }

    // optional float frame_rate_max = 11;
    if (has_frame_rate_max()) {
      total_size += 1 + 4;
    }

    // optional float frame_rate_avg = 12;
    if (has_frame_rate_avg()) {
      total_size += 1 + 4;
    }

    // optional float cpu_time_min = 13;
    if (has_cpu_time_min()) {
      total_size += 1 + 4;
    }

    // optional float cpu_time_max = 14;
    if (has_cpu_time_max()) {
      total_size += 1 + 4;
    }

    // optional float cpu_time_avg = 15;
    if (has_cpu_time_avg()) {
      total_size += 1 + 4;
    }

    // optional float gpu_time_min = 16;
    if (has_gpu_time_min()) {
      total_size += 2 + 4;
    }

  }
  if (_has_bits_[16 / 32] & (0xffu << (16 % 32))) {
    // optional float gpu_time_max = 17;
    if (has_gpu_time_max()) {
      total_size += 2 + 4;
    }

    // optional float gpu_time_avg = 18;
    if (has_gpu_time_avg()) {
      total_size += 2 + 4;
    }

    // optional uint64 vram_avg_used = 19;
    if (has_vram_avg_used()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->vram_avg_used());
    }

    // optional uint64 vram_min_used = 20;
    if (has_vram_min_used()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->vram_min_used());
    }

    // optional uint64 vram_max_used = 21;
    if (has_vram_max_used()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->vram_max_used());
    }

    // optional uint64 vram_budget = 22;
    if (has_vram_budget()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->vram_budget());
    }

    // optional uint64 vram_total = 23;
    if (has_vram_total()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->vram_total());
    }

    // optional uint32 monsters_min_count = 24;
    if (has_monsters_min_count()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->monsters_min_count());
    }

  }
  if (_has_bits_[24 / 32] & (0xffu << (24 % 32))) {
    // optional uint32 monsters_max_count = 25;
    if (has_monsters_max_count()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->monsters_max_count());
    }

    // optional float monsters_avg_count = 26;
    if (has_monsters_avg_count()) {
      total_size += 2 + 4;
    }

  }
  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
