// bgs::protocol::account::v1::GameStatus::ByteSize, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141182B30
int bgs::protocol::account::v1::GameStatus::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool is_suspended = 4;
    if (has_is_suspended()) {
      total_size += 1 + 1;
    }

    // optional bool is_banned = 5;
    if (has_is_banned()) {
      total_size += 1 + 1;
    }

    // optional uint64 suspension_expires = 6;
    if (has_suspension_expires()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt64Size(
          this->suspension_expires());
    }

    // optional fixed32 program = 7;
    if (has_program()) {
      total_size += 1 + 4;
    }

    // optional bool is_locked = 8;
    if (has_is_locked()) {
      total_size += 1 + 1;
    }

    // optional bool is_bam_unlockable = 9;
    if (has_is_bam_unlockable()) {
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
