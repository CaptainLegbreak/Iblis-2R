// WireFormatLite::MessageSizeNoVirtual<Blizzard::Telemetry::Fenway::Client::StatEntry>, from google/protobuf/wire_format_lite_inl.h
#include "common_stat_entry.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline int Blizzard::Telemetry::Fenway::Client::StatEntry::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32 id = 1;
    if (has_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->id());
    }

    // optional string name = 2;
    if (has_name()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->name());
    }

    // optional int64 value = 3;
    if (has_value()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int64Size(
          this->value());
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

// 0x00000001406B58D0
template <> int WireFormatLite::MessageSizeNoVirtual< ::Blizzard::Telemetry::Fenway::Client::StatEntry>(
    const ::Blizzard::Telemetry::Fenway::Client::StatEntry& value) {
  return LengthDelimitedSize(
      value.::Blizzard::Telemetry::Fenway::Client::StatEntry::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
