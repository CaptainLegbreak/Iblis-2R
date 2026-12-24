// WireFormatLite::MessageSizeNoVirtual<bgs::protocol::account::v1::AccountLicense>, from google/protobuf/wire_format_lite_inl.h
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline int bgs::protocol::account::v1::AccountLicense::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // required uint32 id = 1;
    if (has_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->id());
    }

    // optional uint64 expires = 2;
    if (has_expires()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->expires());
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

// 0x000000014110B6B0
template <> int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::AccountLicense>(
    const ::bgs::protocol::account::v1::AccountLicense& value) {
  return LengthDelimitedSize(
      value.::bgs::protocol::account::v1::AccountLicense::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
