// bgs::protocol::account::v1::GameLevelInfo::SerializeWithCachedSizes, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141180FA0
void bgs::protocol::account::v1::GameLevelInfo::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.account.v1.GameLevelInfo)
  // optional bool is_trial = 4;
  if (has_is_trial()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(4, this->is_trial(), output);
  }

  // optional bool is_lifetime = 5;
  if (has_is_lifetime()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(5, this->is_lifetime(), output);
  }

  // optional bool is_restricted = 6;
  if (has_is_restricted()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(6, this->is_restricted(), output);
  }

  // optional bool is_beta = 7;
  if (has_is_beta()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(7, this->is_beta(), output);
  }

  // optional string name = 8;
  if (has_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      8, this->name(), output);
  }

  // optional fixed32 program = 9;
  if (has_program()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(9, this->program(), output);
  }

  // repeated .bgs.protocol.account.v1.AccountLicense licenses = 10;
  for (int i = 0; i < this->licenses_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      10, this->licenses(i), output);
  }

  // optional uint32 realm_permissions = 11;
  if (has_realm_permissions()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(11, this->realm_permissions(), output);
  }

  // optional uint64 last_logout_time_ms = 12 [deprecated = true];
  if (has_last_logout_time_ms()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(12, this->last_logout_time_ms(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.account.v1.GameLevelInfo)
}
