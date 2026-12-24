// WireFormatLite::MessageSizeNoVirtual<bgs::protocol::account::v2::GameAccountHandle>, from google/protobuf/wire_format_lite_inl.h
#include "bgs/low/pb/client/api/client/v2/game_account_handle.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline int bgs::protocol::account::v2::GameAccountHandle::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint64 id = 1;
    if (has_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->id());
    }

    // optional uint32 title_id = 2;
    if (has_title_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->title_id());
    }

    // optional uint32 region = 3;
    if (has_region()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->region());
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

// 0x00000001411FDCC0
template <> int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v2::GameAccountHandle>(
    const ::bgs::protocol::account::v2::GameAccountHandle& value) {
  return LengthDelimitedSize(
      value.::bgs::protocol::account::v2::GameAccountHandle::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
