// bgs::protocol::authentication::v1::LogonResult::SerializeWithCachedSizes, as protoc wrote it in authentication_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/authentication_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411CC580
void bgs::protocol::authentication::v1::LogonResult::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.authentication.v1.LogonResult)
  // required uint32 error_code = 1;
  if (has_error_code()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(1, this->error_code(), output);
  }

  // optional .bgs.protocol.EntityId account_id = 2;
  if (has_account_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->account_id(), output);
  }

  // repeated .bgs.protocol.EntityId game_account_id = 3;
  for (int i = 0; i < this->game_account_id_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->game_account_id(i), output);
  }

  // optional string email = 4;
  if (has_email()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      4, this->email(), output);
  }

  // repeated uint32 available_region = 5;
  for (int i = 0; i < this->available_region_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      5, this->available_region(i), output);
  }

  // optional uint32 connected_region = 6;
  if (has_connected_region()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(6, this->connected_region(), output);
  }

  // optional string battle_tag = 7;
  if (has_battle_tag()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      7, this->battle_tag(), output);
  }

  // optional string geoip_country = 8;
  if (has_geoip_country()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      8, this->geoip_country(), output);
  }

  // optional bytes session_key = 9;
  if (has_session_key()) {
    ::google::protobuf::internal::WireFormatLite::WriteBytesMaybeAliased(
      9, this->session_key(), output);
  }

  // optional bool restricted_mode = 10;
  if (has_restricted_mode()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(10, this->restricted_mode(), output);
  }

  // optional string client_id = 11;
  if (has_client_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      11, this->client_id(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.authentication.v1.LogonResult)
}
