// bgs::protocol::account::v1::GameTimeInfo::ByteSize, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141181BF0
int bgs::protocol::account::v1::GameTimeInfo::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool is_unlimited_play_time = 3;
    if (has_is_unlimited_play_time()) {
      total_size += 1 + 1;
    }

    // optional uint64 play_time_expires = 5;
    if (has_play_time_expires()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->play_time_expires());
    }

    // optional bool is_subscription = 6;
    if (has_is_subscription()) {
      total_size += 1 + 1;
    }

    // optional bool is_recurring_subscription = 7;
    if (has_is_recurring_subscription()) {
      total_size += 1 + 1;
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
