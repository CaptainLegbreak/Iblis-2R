// Blizzard::Telemetry::Fenway::Client::LoadingScreenUpdated::Clear, as protoc wrote it in client_loading_screen_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_loading_screen_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014072BEA0
void Blizzard::Telemetry::Fenway::Client::LoadingScreenUpdated::Clear() {
  if (_has_bits_[0 / 32] & 31) {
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
    loading_screen_duration_ms_ = GOOGLE_ULONGLONG(0);
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
