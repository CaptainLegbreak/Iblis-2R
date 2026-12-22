// Blizzard::Telemetry::Fenway::Client::PerformanceDecreaseUpdate::Clear, as protoc wrote it in performance_decrease_update.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "performance_decrease_update.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140D7B510
void Blizzard::Telemetry::Fenway::Client::PerformanceDecreaseUpdate::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<PerformanceDecreaseUpdate*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 255) {
    ZR_(recovered_, window_focus_dropped_);
    if (has_game_context()) {
      if (game_context_ != NULL) game_context_->::Blizzard::Telemetry::Fenway::Client::GameContext::Clear();
    }
    if (has_cpu_details()) {
      if (cpu_details_ != NULL) cpu_details_->::Blizzard::Telemetry::Fenway::Client::CpuDetails::Clear();
    }
    if (has_gpu_details()) {
      if (gpu_details_ != NULL) gpu_details_->::Blizzard::Telemetry::Fenway::Client::GpuDetails::Clear();
    }
    if (has_memory_details()) {
      if (memory_details_ != NULL) memory_details_->::Blizzard::Telemetry::Fenway::Client::MemoryDetails::Clear();
    }
    if (has_graphics_settings()) {
      if (graphics_settings_ != NULL) graphics_settings_->::Blizzard::Telemetry::Fenway::Client::GraphicsSettings::Clear();
    }
  }
  if (_has_bits_[8 / 32] & 65280) {
    ZR_(frame_rate_min_, gpu_time_min_);
  }
  if (_has_bits_[16 / 32] & 16711680) {
    ZR_(gpu_time_max_, monsters_min_count_);
  }
  ZR_(monsters_max_count_, monsters_avg_count_);

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
