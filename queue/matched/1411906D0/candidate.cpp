// WireFormatLite::MessageSizeNoVirtual<bgs::protocol::account::v1::CAIS>, from google/protobuf/wire_format_lite_inl.h
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline int bgs::protocol::account::v1::CAIS::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32 played_minutes = 1;
    if (has_played_minutes()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->played_minutes());
    }

    // optional uint32 rested_minutes = 2;
    if (has_rested_minutes()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->rested_minutes());
    }

    // optional uint64 last_heard_time = 3;
    if (has_last_heard_time()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->last_heard_time());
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

// 0x00000001411906D0
template <> int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::CAIS>(
    const ::bgs::protocol::account::v1::CAIS& value) {
  return LengthDelimitedSize(
      value.::bgs::protocol::account::v1::CAIS::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
