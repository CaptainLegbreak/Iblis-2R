// bgs::protocol::account::v1::GameAccountFieldOptions::ByteSize, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/account_types.ltcg.h"

// 0x000000014117B010
int bgs::protocol::account::v1::GameAccountFieldOptions::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool all_fields = 1;
    if (has_all_fields()) {
      total_size += 1 + 1;
    }

    // optional bool field_game_level_info = 2;
    if (has_field_game_level_info()) {
      total_size += 1 + 1;
    }

    // optional bool field_game_time_info = 3;
    if (has_field_game_time_info()) {
      total_size += 1 + 1;
    }

    // optional bool field_game_status = 4;
    if (has_field_game_status()) {
      total_size += 1 + 1;
    }

    // optional bool field_raf_info = 5;
    if (has_field_raf_info()) {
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
