// WireFormatLite::MessageSizeNoVirtual<bgs::protocol::block_list::v1::client::BlockedPlayer>, from google/protobuf/wire_format_lite_inl.h
#include "bgs/low/pb/client/api/client/v1/block_list_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline int bgs::protocol::block_list::v1::client::BlockedPlayer::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint64 id = 1;
    if (has_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->id());
    }

    // optional string battle_tag = 2;
    if (has_battle_tag()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->battle_tag());
    }

    // optional uint64 creation_time_us = 4;
    if (has_creation_time_us()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->creation_time_us());
    }

    // optional uint64 modified_time_us = 5;
    if (has_modified_time_us()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->modified_time_us());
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

// 0x000000014122B250
template <> int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::block_list::v1::client::BlockedPlayer>(
    const ::bgs::protocol::block_list::v1::client::BlockedPlayer& value) {
  return LengthDelimitedSize(
      value.::bgs::protocol::block_list::v1::client::BlockedPlayer::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
