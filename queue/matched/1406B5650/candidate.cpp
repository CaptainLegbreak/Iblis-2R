// WireFormatLite::MessageSizeNoVirtual<Blizzard::Telemetry::Fenway::Client::InventoryState>, from google/protobuf/wire_format_lite_inl.h
#include "common_inventory_state.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline int Blizzard::Telemetry::Fenway::Client::InventoryState::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[1 / 32] & (0xffu << (1 % 32))) {
    // optional uint64 gold_carried = 2;
    if (has_gold_carried()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->gold_carried());
    }

    // optional uint64 gold_bank = 3;
    if (has_gold_bank()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->gold_bank());
    }

    // optional uint32 charm_count = 4;
    if (has_charm_count()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->charm_count());
    }

  }
  // repeated .Blizzard.Telemetry.Fenway.Client.Item items = 1;
  total_size += 1 * this->items_size();
  for (int i = 0; i < this->items_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->items(i));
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

// 0x00000001406B5650
template <> int WireFormatLite::MessageSizeNoVirtual< ::Blizzard::Telemetry::Fenway::Client::InventoryState>(
    const ::Blizzard::Telemetry::Fenway::Client::InventoryState& value) {
  return LengthDelimitedSize(
      value.::Blizzard::Telemetry::Fenway::Client::InventoryState::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
