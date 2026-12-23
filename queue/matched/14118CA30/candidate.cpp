// bgs::protocol::account::v1::AccountInfo::ByteSize, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/account_types.ltcg.h"

// account_types.pb.cc, inlined here by link-time code generation
__forceinline int bgs::protocol::account::v1::AccountPrivacySetting::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool is_using_rid = 1;
    if (has_is_using_rid()) {
      total_size += 1 + 1;
    }

    // optional bool is_visible_for_view_friends = 2;
    if (has_is_visible_for_view_friends()) {
      total_size += 1 + 1;
    }

    // optional bool is_hidden_from_friend_finder = 3;
    if (has_is_hidden_from_friend_finder()) {
      total_size += 1 + 1;
    }

    // optional bool only_allow_friend_whispers = 4;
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

// 0x000000014118CA30
int bgs::protocol::account::v1::AccountInfo::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string battle_tag = 1;
    if (has_battle_tag()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->battle_tag());
    }

    // optional string email = 2;
    if (has_email()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->email());
    }

    // optional string phone_number = 3;
    if (has_phone_number()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->phone_number());
    }

    // optional string full_name = 4;
    if (has_full_name()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->full_name());
    }

    // optional string birthdate = 5;
    if (has_birthdate()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->birthdate());
    }

    // optional string country = 6;
    if (has_country()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->country());
    }

    // optional string default_currency = 7;
    if (has_default_currency()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->default_currency());
    }

    // optional uint32 preferred_region = 8;
    if (has_preferred_region()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->preferred_region());
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional uint32 ratings_board_minimum_age = 9;
    if (has_ratings_board_minimum_age()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->ratings_board_minimum_age());
    }

    // optional bool has_parental_control = 10;
    if (has_has_parental_control()) {
      total_size += 1 + 1;
    }

    // optional bool is_email_verified = 11;
    if (has_is_email_verified()) {
      total_size += 1 + 1;
    }

    // optional bool is_sms_protected = 12;
    if (has_is_sms_protected()) {
      total_size += 1 + 1;
    }

    // optional bool is_headless_account = 13;
    if (has_is_headless_account()) {
      total_size += 1 + 1;
    }

    // optional bool is_employee = 14;
    if (has_is_employee()) {
      total_size += 1 + 1;
    }

    // optional bool is_test_account = 15;
    if (has_is_test_account()) {
      total_size += 1 + 1;
    }

    // optional .bgs.protocol.account.v1.AccountPrivacySetting privacy_setting = 16;
    if (has_privacy_setting()) {
      total_size += 2 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->privacy_setting());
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
