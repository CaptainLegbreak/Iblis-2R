// bgs::protocol::authentication::v2::client::LogonRecord::SerializeWithCachedSizes, as protoc wrote it in authentication_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/authentication_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014128A0B0
void bgs::protocol::authentication::v2::client::LogonRecord::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.authentication.v2.client.LogonRecord)
  // optional uint64 account_id = 1;
  if (has_account_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(1, this->account_id(), output);
  }

  // repeated .bgs.protocol.account.v2.GameAccountHandle game_account = 2;
  for (int i = 0; i < this->game_account_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->game_account(i), output);
  }

  // optional string battle_tag = 3;
  if (has_battle_tag()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->battle_tag(), output);
  }

  // optional string geoip_country = 4;
  if (has_geoip_country()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      4, this->geoip_country(), output);
  }

  // optional bytes session_key = 5;
  if (has_session_key()) {
    ::google::protobuf::internal::WireFormatLite::WriteBytesMaybeAliased(
      5, this->session_key(), output);
  }

  // optional bool employee_only_mode = 6;
  if (has_employee_only_mode()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(6, this->employee_only_mode(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.authentication.v2.client.LogonRecord)
}
