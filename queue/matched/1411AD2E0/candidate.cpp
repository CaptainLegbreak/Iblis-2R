// WireFormatLite::MessageSizeNoVirtual<bgs::protocol::channel::v2::UniqueChannelType>, from google/protobuf/wire_format_lite_inl.h
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline int bgs::protocol::channel::v2::UniqueChannelType::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional fixed32 program = 2;
    if (has_program()) {
      total_size += 1 + 4;
    }

    // optional string channel_type = 3;
    if (has_channel_type()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->channel_type());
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

// 0x00000001411AD2E0
template <> int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::channel::v2::UniqueChannelType>(
    const ::bgs::protocol::channel::v2::UniqueChannelType& value) {
  return LengthDelimitedSize(
      value.::bgs::protocol::channel::v2::UniqueChannelType::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
