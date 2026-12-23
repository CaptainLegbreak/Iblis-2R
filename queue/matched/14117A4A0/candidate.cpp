// bgs::protocol::account::v1::AccountFieldOptions::SerializeWithCachedSizesToArray, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Bool
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/account_types.ltcg.h"

// 0x000000014117A4A0
::google::protobuf::uint8* bgs::protocol::account::v1::AccountFieldOptions::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.account.v1.AccountFieldOptions)
  // optional bool all_fields = 1;
  if (has_all_fields()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(1, this->all_fields(), target);
  }

  // optional bool field_account_level_info = 2;
  if (has_field_account_level_info()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(2, this->field_account_level_info(), target);
  }

  // optional bool field_privacy_info = 3;
  if (has_field_privacy_info()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(3, this->field_privacy_info(), target);
  }

  // optional bool field_parental_control_info = 4;
  if (has_field_parental_control_info()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(4, this->field_parental_control_info(), target);
  }

  // optional bool field_game_level_info = 6;
  if (has_field_game_level_info()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(6, this->field_game_level_info(), target);
  }

  // optional bool field_game_status = 7;
  if (has_field_game_status()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(7, this->field_game_status(), target);
  }

  // optional bool field_game_accounts = 8;
  if (has_field_game_accounts()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(8, this->field_game_accounts(), target);
  }

  // optional bool field_security_status = 9;
  if (has_field_security_status()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(9, this->field_security_status(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.account.v1.AccountFieldOptions)
  return target;
}
