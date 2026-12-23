// bgs::protocol::account::v1::AccountLevelInfo::SerializeWithCachedSizesToArray, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::AccountLicense>(int field_number_arg, const ::bgs::protocol::account::v1::AccountLicense& value, uint8* target);   // 0x000000014118FB90

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// account_types.pb.cc, inlined here by link-time code generation
__forceinline ::google::protobuf::uint8* bgs::protocol::account::v1::OptIns::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.account.v1.OptIns)
  // repeated uint64 ids = 1 [packed = true];
  if (this->ids_size() > 0) {
    target = ::google::protobuf::internal::WireFormatLite::WriteTagToArray(
      1,
      ::google::protobuf::internal::WireFormatLite::WIRETYPE_LENGTH_DELIMITED,
      target);
    target = ::google::protobuf::io::CodedOutputStream::WriteVarint32ToArray(
      _ids_cached_byte_size_, target);
  }
  for (int i = 0; i < this->ids_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteUInt64NoTagToArray(this->ids(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.account.v1.OptIns)
  return target;
}

// 0x000000014117DBC0
::google::protobuf::uint8* bgs::protocol::account::v1::AccountLevelInfo::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.account.v1.AccountLevelInfo)
  // repeated .bgs.protocol.account.v1.AccountLicense licenses = 3;
  for (int i = 0; i < this->licenses_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        3, this->licenses(i), target);
  }

  // optional fixed32 default_currency = 4;
  if (has_default_currency()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFixed32ToArray(4, this->default_currency(), target);
  }

  // optional string country = 5;
  if (has_country()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        5, this->country(), target);
  }

  // optional uint32 preferred_region = 6;
  if (has_preferred_region()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(6, this->preferred_region(), target);
  }

  // optional string full_name = 7;
  if (has_full_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        7, this->full_name(), target);
  }

  // optional string battle_tag = 8;
  if (has_battle_tag()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        8, this->battle_tag(), target);
  }

  // optional bool muted = 9;
  if (has_muted()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(9, this->muted(), target);
  }

  // optional bool manual_review = 10;
  if (has_manual_review()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(10, this->manual_review(), target);
  }

  // optional bool account_paid_any = 11;
  if (has_account_paid_any()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(11, this->account_paid_any(), target);
  }

  // optional .bgs.protocol.account.v1.IdentityVerificationStatus identity_check_status = 12;
  if (has_identity_check_status()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteEnumToArray(
      12, this->identity_check_status(), target);
  }

  // optional string email = 13;
  if (has_email()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        13, this->email(), target);
  }

  // optional bool headless_account = 14;
  if (has_headless_account()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(14, this->headless_account(), target);
  }

  // optional bool test_account = 15;
  if (has_test_account()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(15, this->test_account(), target);
  }

  // optional bool is_sms_protected = 17;
  if (has_is_sms_protected()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(17, this->is_sms_protected(), target);
  }

  // optional uint32 ratings_board_minimum_age = 18;
  if (has_ratings_board_minimum_age()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(18, this->ratings_board_minimum_age(), target);
  }

  // optional string phone_number = 19;
  if (has_phone_number()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        19, this->phone_number(), target);
  }

  // optional string birthdate = 20;
  if (has_birthdate()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        20, this->birthdate(), target);
  }

  // optional bool legal_country_feature_restrictions_applied = 21;
  if (has_legal_country_feature_restrictions_applied()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(21, this->legal_country_feature_restrictions_applied(), target);
  }

  // optional .bgs.protocol.account.v1.OptIns opt_ins = 22;
  if (has_opt_ins()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        22, this->opt_ins(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.account.v1.AccountLevelInfo)
  return target;
}
