// bgs::protocol::account::v1::AccountLevelInfo::SerializeWithCachedSizes, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014117D7C0
void bgs::protocol::account::v1::AccountLevelInfo::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.account.v1.AccountLevelInfo)
  // repeated .bgs.protocol.account.v1.AccountLicense licenses = 3;
  for (int i = 0; i < this->licenses_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->licenses(i), output);
  }

  // optional fixed32 default_currency = 4;
  if (has_default_currency()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(4, this->default_currency(), output);
  }

  // optional string country = 5;
  if (has_country()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      5, this->country(), output);
  }

  // optional uint32 preferred_region = 6;
  if (has_preferred_region()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(6, this->preferred_region(), output);
  }

  // optional string full_name = 7;
  if (has_full_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      7, this->full_name(), output);
  }

  // optional string battle_tag = 8;
  if (has_battle_tag()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      8, this->battle_tag(), output);
  }

  // optional bool muted = 9;
  if (has_muted()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(9, this->muted(), output);
  }

  // optional bool manual_review = 10;
  if (has_manual_review()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(10, this->manual_review(), output);
  }

  // optional bool account_paid_any = 11;
  if (has_account_paid_any()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(11, this->account_paid_any(), output);
  }

  // optional .bgs.protocol.account.v1.IdentityVerificationStatus identity_check_status = 12;
  if (has_identity_check_status()) {
    ::google::protobuf::internal::WireFormatLite::WriteEnum(
      12, this->identity_check_status(), output);
  }

  // optional string email = 13;
  if (has_email()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      13, this->email(), output);
  }

  // optional bool headless_account = 14;
  if (has_headless_account()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(14, this->headless_account(), output);
  }

  // optional bool test_account = 15;
  if (has_test_account()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(15, this->test_account(), output);
  }

  // optional bool is_sms_protected = 17;
  if (has_is_sms_protected()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(17, this->is_sms_protected(), output);
  }

  // optional uint32 ratings_board_minimum_age = 18;
  if (has_ratings_board_minimum_age()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(18, this->ratings_board_minimum_age(), output);
  }

  // optional string phone_number = 19;
  if (has_phone_number()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      19, this->phone_number(), output);
  }

  // optional string birthdate = 20;
  if (has_birthdate()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      20, this->birthdate(), output);
  }

  // optional bool legal_country_feature_restrictions_applied = 21;
  if (has_legal_country_feature_restrictions_applied()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(21, this->legal_country_feature_restrictions_applied(), output);
  }

  // optional .bgs.protocol.account.v1.OptIns opt_ins = 22;
  if (has_opt_ins()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      22, this->opt_ins(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.account.v1.AccountLevelInfo)
}
