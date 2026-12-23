// bgs::protocol::account::v1::AccountPrivacySetting::SerializeWithCachedSizesToArray, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Bool
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014118B0A0
::google::protobuf::uint8* bgs::protocol::account::v1::AccountPrivacySetting::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.account.v1.AccountPrivacySetting)
  // optional bool is_using_rid = 1;
  if (has_is_using_rid()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(1, this->is_using_rid(), target);
  }

  // optional bool is_visible_for_view_friends = 2;
  if (has_is_visible_for_view_friends()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(2, this->is_visible_for_view_friends(), target);
  }

  // optional bool is_hidden_from_friend_finder = 3;
  if (has_is_hidden_from_friend_finder()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(3, this->is_hidden_from_friend_finder(), target);
  }

  // optional bool only_allow_friend_whispers = 4;
  if (has_only_allow_friend_whispers()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(4, this->only_allow_friend_whispers(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.account.v1.AccountPrivacySetting)
  return target;
}
