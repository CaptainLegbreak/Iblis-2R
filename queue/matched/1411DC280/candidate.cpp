// WireFormatLite::MessageSizeNoVirtual<bgs::protocol::recent_players::v1::client::RecentPlayer>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v1/recent_players_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v1/recent_players_types.ltcg.h"

__forceinline int bgs::protocol::recent_players::v1::client::RecentPlayer::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint64 id = 1;
    if (has_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->id());
    }

    // optional fixed32 program = 2;
    if (has_program()) {
      total_size += 1 + 4;
    }

    // optional uint64 creation_time_us = 5;
    if (has_creation_time_us()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->creation_time_us());
    }

    // optional uint64 modified_time_us = 6;
    if (has_modified_time_us()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->modified_time_us());
    }

    // optional uint64 counter = 7;
    if (has_counter()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->counter());
    }

  }
  // repeated .bgs.protocol.v2.Attribute attribute = 4;
  total_size += 1 * this->attribute_size();
  for (int i = 0; i < this->attribute_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->attribute(i));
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

// 0x00000001411DC280
template <> int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::recent_players::v1::client::RecentPlayer>(
    const ::bgs::protocol::recent_players::v1::client::RecentPlayer& value) {
  return LengthDelimitedSize(
      value.::bgs::protocol::recent_players::v1::client::RecentPlayer::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
