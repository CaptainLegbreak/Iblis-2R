// bgs::protocol::account::v1::PrivacyInfo::ByteSize, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014117F250
int bgs::protocol::account::v1::PrivacyInfo::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool is_using_rid = 3;
    if (has_is_using_rid()) {
      total_size += 1 + 1;
    }

    // optional bool is_visible_for_view_friends = 4;
    if (has_is_visible_for_view_friends()) {
      total_size += 1 + 1;
    }

    // optional bool is_hidden_from_friend_finder = 5;
    if (has_is_hidden_from_friend_finder()) {
      total_size += 1 + 1;
    }

    // optional .bgs.protocol.account.v1.PrivacyInfo.GameInfoPrivacy game_info_privacy = 6 [default = PRIVACY_FRIENDS];
    if (has_game_info_privacy()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(this->game_info_privacy());
    }

    // optional bool only_allow_friend_whispers = 7;
    if (has_only_allow_friend_whispers()) {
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
