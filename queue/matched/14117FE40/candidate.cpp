// bgs::protocol::account::v1::ParentalControlInfo::ByteSize, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014117FE40
int bgs::protocol::account::v1::ParentalControlInfo::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string timezone = 3;
    if (has_timezone()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->timezone());
    }

    // optional uint32 minutes_per_day = 4;
    if (has_minutes_per_day()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->minutes_per_day());
    }

    // optional uint32 minutes_per_week = 5;
    if (has_minutes_per_week()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->minutes_per_week());
    }

    // optional bool can_receive_voice = 6;
    if (has_can_receive_voice()) {
      total_size += 1 + 1;
    }

    // optional bool can_send_voice = 7;
    if (has_can_send_voice()) {
      total_size += 1 + 1;
    }

    // optional bool can_join_group = 9;
    if (has_can_join_group()) {
      total_size += 1 + 1;
    }

    // optional bool can_use_profile = 10;
    if (has_can_use_profile()) {
      total_size += 1 + 1;
    }

  }
  // repeated bool play_schedule = 8;
  {
    int data_size = 0;
    data_size = 1 * this->play_schedule_size();
    total_size += 1 * this->play_schedule_size() + data_size;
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
