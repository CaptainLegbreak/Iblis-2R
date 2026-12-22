// bgs::protocol::account::v1::GameTimeRemainingInfo::ByteSize, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411821E0
int bgs::protocol::account::v1::GameTimeRemainingInfo::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32 minutes_remaining = 1;
    if (has_minutes_remaining()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->minutes_remaining());
    }

    // optional uint32 parental_daily_minutes_remaining = 2;
    if (has_parental_daily_minutes_remaining()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->parental_daily_minutes_remaining());
    }

    // optional uint32 parental_weekly_minutes_remaining = 3;
    if (has_parental_weekly_minutes_remaining()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->parental_weekly_minutes_remaining());
    }

    // optional uint32 seconds_remaining_until_kick = 4 [deprecated = true];
    if (has_seconds_remaining_until_kick()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->seconds_remaining_until_kick());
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
