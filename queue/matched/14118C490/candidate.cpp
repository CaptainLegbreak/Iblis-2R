// bgs::protocol::account::v1::AccountInfo::SerializeWithCachedSizes, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014118C490
void bgs::protocol::account::v1::AccountInfo::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.account.v1.AccountInfo)
  // optional string battle_tag = 1;
  if (has_battle_tag()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->battle_tag(), output);
  }

  // optional string email = 2;
  if (has_email()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->email(), output);
  }

  // optional string phone_number = 3;
  if (has_phone_number()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->phone_number(), output);
  }

  // optional string full_name = 4;
  if (has_full_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      4, this->full_name(), output);
  }

  // optional string birthdate = 5;
  if (has_birthdate()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      5, this->birthdate(), output);
  }

  // optional string country = 6;
  if (has_country()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      6, this->country(), output);
  }

  // optional string default_currency = 7;
  if (has_default_currency()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      7, this->default_currency(), output);
  }

  // optional uint32 preferred_region = 8;
  if (has_preferred_region()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(8, this->preferred_region(), output);
  }

  // optional uint32 ratings_board_minimum_age = 9;
  if (has_ratings_board_minimum_age()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(9, this->ratings_board_minimum_age(), output);
  }

  // optional bool has_parental_control = 10;
  if (has_has_parental_control()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(10, this->has_parental_control(), output);
  }

  // optional bool is_email_verified = 11;
  if (has_is_email_verified()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(11, this->is_email_verified(), output);
  }

  // optional bool is_sms_protected = 12;
  if (has_is_sms_protected()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(12, this->is_sms_protected(), output);
  }

  // optional bool is_headless_account = 13;
  if (has_is_headless_account()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(13, this->is_headless_account(), output);
  }

  // optional bool is_employee = 14;
  if (has_is_employee()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(14, this->is_employee(), output);
  }

  // optional bool is_test_account = 15;
  if (has_is_test_account()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(15, this->is_test_account(), output);
  }

  // optional .bgs.protocol.account.v1.AccountPrivacySetting privacy_setting = 16;
  if (has_privacy_setting()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      16, this->privacy_setting(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.account.v1.AccountInfo)
}
