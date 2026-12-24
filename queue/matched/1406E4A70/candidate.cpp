// Blizzard::Telemetry::Fenway::Client::MemoryDetails::Clear, as protoc wrote it in settings_system_memory.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_system_memory.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001406E4A70
void Blizzard::Telemetry::Fenway::Client::MemoryDetails::Clear() {
  total_memory_gb_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
