// WireFormatLite::MessageSizeNoVirtual<Blizzard::Telemetry::Fenway::Client::MemoryDetails>, from google/protobuf/wire_format_lite_inl.h
#include "settings_system_memory.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline int Blizzard::Telemetry::Fenway::Client::MemoryDetails::ByteSize() const {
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

namespace google {
namespace protobuf {
namespace internal {

// 0x00000001406A88E0
template <> int WireFormatLite::MessageSizeNoVirtual< ::Blizzard::Telemetry::Fenway::Client::MemoryDetails>(
    const ::Blizzard::Telemetry::Fenway::Client::MemoryDetails& value) {
  return LengthDelimitedSize(
      value.::Blizzard::Telemetry::Fenway::Client::MemoryDetails::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
