// Blizzard::Telemetry::Fenway::Client::MemoryDetails::ByteSize, as protoc wrote it in settings_system_memory.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "settings_system_memory.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "settings_system_memory.ltcg.h"

// 0x0000000140754970
int Blizzard::Telemetry::Fenway::Client::MemoryDetails::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional float total_memory_gb = 1;
    if (has_total_memory_gb()) {
      total_size += 1 + 4;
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
