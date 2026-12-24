// WireFormatLite::MessageSizeNoVirtual<bgs::protocol::connection::v1::BoundService>, from google/protobuf/wire_format_lite_inl.h
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline int bgs::protocol::connection::v1::BoundService::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // required fixed32 hash = 1;
    if (has_hash()) {
      total_size += 1 + 4;
    }

    // required uint32 id = 2;
    if (has_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->id());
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

// 0x00000001411F5930
template <> int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::connection::v1::BoundService>(
    const ::bgs::protocol::connection::v1::BoundService& value) {
  return LengthDelimitedSize(
      value.::bgs::protocol::connection::v1::BoundService::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
