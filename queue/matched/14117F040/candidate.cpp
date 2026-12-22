// bgs::protocol::account::v1::PrivacyInfo::SerializeWithCachedSizes, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014117F040
void bgs::protocol::account::v1::PrivacyInfo::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.account.v1.PrivacyInfo)
  // optional bool is_using_rid = 3;
  if (has_is_using_rid()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(3, this->is_using_rid(), output);
  }

  // optional bool is_visible_for_view_friends = 4;
  if (has_is_visible_for_view_friends()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(4, this->is_visible_for_view_friends(), output);
  }

  // optional bool is_hidden_from_friend_finder = 5;
  if (has_is_hidden_from_friend_finder()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(5, this->is_hidden_from_friend_finder(), output);
  }

  // optional .bgs.protocol.account.v1.PrivacyInfo.GameInfoPrivacy game_info_privacy = 6 [default = PRIVACY_FRIENDS];
  if (has_game_info_privacy()) {
    ::google::protobuf::internal::WireFormatLite::WriteEnum(
      6, this->game_info_privacy(), output);
  }

  // optional bool only_allow_friend_whispers = 7;
  if (has_only_allow_friend_whispers()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(7, this->only_allow_friend_whispers(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.account.v1.PrivacyInfo)
}
