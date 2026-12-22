// bgs::protocol::account::v1::AccountFieldOptions::ByteSize, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014117A5C0
int bgs::protocol::account::v1::AccountFieldOptions::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool all_fields = 1;
    if (has_all_fields()) {
      total_size += 1 + 1;
    }

    // optional bool field_account_level_info = 2;
    if (has_field_account_level_info()) {
      total_size += 1 + 1;
    }

    // optional bool field_privacy_info = 3;
    if (has_field_privacy_info()) {
      total_size += 1 + 1;
    }

    // optional bool field_parental_control_info = 4;
    if (has_field_parental_control_info()) {
      total_size += 1 + 1;
    }

    // optional bool field_game_level_info = 6;
    if (has_field_game_level_info()) {
      total_size += 1 + 1;
    }

    // optional bool field_game_status = 7;
    if (has_field_game_status()) {
      total_size += 1 + 1;
    }

    // optional bool field_game_accounts = 8;
    if (has_field_game_accounts()) {
      total_size += 1 + 1;
    }

    // optional bool field_security_status = 9;
    if (has_field_security_status()) {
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
