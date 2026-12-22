// bgs::protocol::account::v1::AccountState::SerializeWithCachedSizes, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411867A0
void bgs::protocol::account::v1::AccountState::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.account.v1.AccountState)
  // optional .bgs.protocol.account.v1.AccountLevelInfo account_level_info = 1;
  if (has_account_level_info()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->account_level_info(), output);
  }

  // optional .bgs.protocol.account.v1.PrivacyInfo privacy_info = 2;
  if (has_privacy_info()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->privacy_info(), output);
  }

  // optional .bgs.protocol.account.v1.ParentalControlInfo parental_control_info = 3;
  if (has_parental_control_info()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->parental_control_info(), output);
  }

  // repeated .bgs.protocol.account.v1.GameLevelInfo game_level_info = 5;
  for (int i = 0; i < this->game_level_info_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      5, this->game_level_info(i), output);
  }

  // repeated .bgs.protocol.account.v1.GameStatus game_status = 6;
  for (int i = 0; i < this->game_status_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      6, this->game_status(i), output);
  }

  // repeated .bgs.protocol.account.v1.GameAccountList game_accounts = 7;
  for (int i = 0; i < this->game_accounts_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      7, this->game_accounts(i), output);
  }

  // optional .bgs.protocol.account.v1.SecurityStatus security_status = 8;
  if (has_security_status()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      8, this->security_status(), output);
  }

  // optional .bgs.protocol.account.v1.PlayScheduleRestriction government_curfew = 9;
  if (has_government_curfew()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      9, this->government_curfew(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.account.v1.AccountState)
}
