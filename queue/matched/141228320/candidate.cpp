// WireFormatLite::MessageSizeNoVirtual<bgs::protocol::ContentHandle>, from google/protobuf/wire_format_lite_inl.h
#include "bgs/low/pb/client/content_handle_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline int bgs::protocol::ContentHandle::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // required fixed32 region = 1;
    if (has_region()) {
      total_size += 1 + 4;
    }

    // required fixed32 usage = 2;
    if (has_usage()) {
      total_size += 1 + 4;
    }

    // required bytes hash = 3;
    if (has_hash()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::BytesSize(
          this->hash());
    }

    // optional string proto_url = 4;
    if (has_proto_url()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->proto_url());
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

// 0x0000000141228320
template <> int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::ContentHandle>(
    const ::bgs::protocol::ContentHandle& value) {
  return LengthDelimitedSize(
      value.::bgs::protocol::ContentHandle::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
