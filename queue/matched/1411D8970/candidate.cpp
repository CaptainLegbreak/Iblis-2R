// WireFormatLite::MessageSizeNoVirtual<bgs::protocol::friends::v2::client::UserDescription>, from google/protobuf/wire_format_lite_inl.h
#include "bgs/low/pb/client/api/client/v2/friends_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline int bgs::protocol::friends::v2::client::UserDescription::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint64 account_id = 1;
    if (has_account_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->account_id());
    }

    // optional string battle_tag = 2;
    if (has_battle_tag()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->battle_tag());
    }

    // optional string full_name = 3;
    if (has_full_name()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->full_name());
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

// 0x00000001411D8970
template <> int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::friends::v2::client::UserDescription>(
    const ::bgs::protocol::friends::v2::client::UserDescription& value) {
  return LengthDelimitedSize(
      value.::bgs::protocol::friends::v2::client::UserDescription::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
