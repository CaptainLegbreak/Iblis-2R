// WireFormatLite::MessageSizeNoVirtual<bgs::protocol::channel::v2::ChannelSlot>, from google/protobuf/wire_format_lite_inl.h
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline int bgs::protocol::channel::v2::ChannelSlot::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool reserved = 1;
    if (has_reserved()) {
      total_size += 1 + 1;
    }

    // optional bool rejoin = 2;
    if (has_rejoin()) {
      total_size += 1 + 1;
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

// 0x0000000141129B20
template <> int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::channel::v2::ChannelSlot>(
    const ::bgs::protocol::channel::v2::ChannelSlot& value) {
  return LengthDelimitedSize(
      value.::bgs::protocol::channel::v2::ChannelSlot::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
