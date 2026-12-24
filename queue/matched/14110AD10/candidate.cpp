// WireFormatLite::MessageSizeNoVirtual<bgs::protocol::EntityId>, from google/protobuf/wire_format_lite_inl.h
#include "bgs/low/pb/client/entity_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline int bgs::protocol::EntityId::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // required fixed64 high = 1;
    if (has_high()) {
      total_size += 1 + 8;
    }

    // required fixed64 low = 2;
    if (has_low()) {
      total_size += 1 + 8;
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

// 0x000000014110AD10
template <> int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::EntityId>(
    const ::bgs::protocol::EntityId& value) {
  return LengthDelimitedSize(
      value.::bgs::protocol::EntityId::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
