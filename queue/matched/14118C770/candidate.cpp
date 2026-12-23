// bgs::protocol::account::v1::AccountInfo::SerializeWithCachedSizesToArray, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_KEPT_UInt32
#define IBLIS_KEPT_Bool
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/account_types.ltcg.h"

// account_types.pb.cc, inlined here by link-time code generation
__forceinline ::google::protobuf::uint8* bgs::protocol::account::v1::AccountPrivacySetting::SerializeWithCachedSizesToArray(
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

// 0x000000014118C770
::google::protobuf::uint8* bgs::protocol::account::v1::AccountInfo::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.account.v1.AccountInfo)
  // optional string battle_tag = 1;
  if (has_battle_tag()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        1, this->battle_tag(), target);
  }

  // optional string email = 2;
  if (has_email()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        2, this->email(), target);
  }

  // optional string phone_number = 3;
  if (has_phone_number()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        3, this->phone_number(), target);
  }

  // optional string full_name = 4;
  if (has_full_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        4, this->full_name(), target);
  }

  // optional string birthdate = 5;
  if (has_birthdate()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        5, this->birthdate(), target);
  }

  // optional string country = 6;
  if (has_country()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        6, this->country(), target);
  }

  // optional string default_currency = 7;
  if (has_default_currency()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        7, this->default_currency(), target);
  }

  // optional uint32 preferred_region = 8;
  if (has_preferred_region()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(8, this->preferred_region(), target);
  }

  // optional uint32 ratings_board_minimum_age = 9;
  if (has_ratings_board_minimum_age()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(9, this->ratings_board_minimum_age(), target);
  }

  // optional bool has_parental_control = 10;
  if (has_has_parental_control()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(10, this->has_parental_control(), target);
  }

  // optional bool is_email_verified = 11;
  if (has_is_email_verified()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(11, this->is_email_verified(), target);
  }

  // optional bool is_sms_protected = 12;
  if (has_is_sms_protected()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(12, this->is_sms_protected(), target);
  }

  // optional bool is_headless_account = 13;
  if (has_is_headless_account()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(13, this->is_headless_account(), target);
  }

  // optional bool is_employee = 14;
  if (has_is_employee()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(14, this->is_employee(), target);
  }

  // optional bool is_test_account = 15;
  if (has_is_test_account()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(15, this->is_test_account(), target);
  }

  // optional .bgs.protocol.account.v1.AccountPrivacySetting privacy_setting = 16;
  if (has_privacy_setting()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        16, this->privacy_setting(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.account.v1.AccountInfo)
  return target;
}
