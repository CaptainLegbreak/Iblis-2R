// bgs::protocol::account::v1::GameAccountFieldTags::ByteSize, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141179B60
int bgs::protocol::account::v1::GameAccountFieldTags::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional fixed32 game_level_info_tag = 2;
    if (has_game_level_info_tag()) {
      total_size += 1 + 4;
    }

    // optional fixed32 game_time_info_tag = 3;
    if (has_game_time_info_tag()) {
      total_size += 1 + 4;
    }

    // optional fixed32 game_status_tag = 4;
    if (has_game_status_tag()) {
      total_size += 1 + 4;
    }

    // optional fixed32 raf_info_tag = 5;
    if (has_raf_info_tag()) {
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
