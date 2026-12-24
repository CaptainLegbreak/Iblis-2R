// WireFormatLite::MessageSizeNoVirtual<bgs::protocol::account::v1::AccountId>, from google/protobuf/wire_format_lite_inl.h
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline int bgs::protocol::account::v1::AccountId::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // required fixed32 id = 1;
    if (has_id()) {
      total_size += 1 + 4;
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

// 0x000000014118E530
template <> int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::AccountId>(
    const ::bgs::protocol::account::v1::AccountId& value) {
  return LengthDelimitedSize(
      value.::bgs::protocol::account::v1::AccountId::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
