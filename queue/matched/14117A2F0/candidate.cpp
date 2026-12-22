// bgs::protocol::account::v1::AccountFieldOptions::SerializeWithCachedSizes, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014117A2F0
void bgs::protocol::account::v1::AccountFieldOptions::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.account.v1.AccountFieldOptions)
  // optional bool all_fields = 1;
  if (has_all_fields()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(1, this->all_fields(), output);
  }

  // optional bool field_account_level_info = 2;
  if (has_field_account_level_info()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(2, this->field_account_level_info(), output);
  }

  // optional bool field_privacy_info = 3;
  if (has_field_privacy_info()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(3, this->field_privacy_info(), output);
  }

  // optional bool field_parental_control_info = 4;
  if (has_field_parental_control_info()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(4, this->field_parental_control_info(), output);
  }

  // optional bool field_game_level_info = 6;
  if (has_field_game_level_info()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(6, this->field_game_level_info(), output);
  }

  // optional bool field_game_status = 7;
  if (has_field_game_status()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(7, this->field_game_status(), output);
  }

  // optional bool field_game_accounts = 8;
  if (has_field_game_accounts()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(8, this->field_game_accounts(), output);
  }

  // optional bool field_security_status = 9;
  if (has_field_security_status()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(9, this->field_security_status(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.account.v1.AccountFieldOptions)
}
