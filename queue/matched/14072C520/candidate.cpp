// Blizzard::Telemetry::Fenway::Client::LoadingScreenUpdated::ByteSize, as protoc wrote it in client_loading_screen_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "client_loading_screen_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::Blizzard::Telemetry::Fenway::Client::MemoryDetails>(const ::Blizzard::Telemetry::Fenway::Client::MemoryDetails& value);   // 0x00000001407185E0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x000000014072C520
int Blizzard::Telemetry::Fenway::Client::LoadingScreenUpdated::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // read once here, as the image does (LTCG); protoc has this->x() below
    const LoadingScreenUpdated* default_instance = default_instance_;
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

    // optional uint64 loading_screen_duration_ms = 5;
    if (has_loading_screen_duration_ms()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->loading_screen_duration_ms());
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
