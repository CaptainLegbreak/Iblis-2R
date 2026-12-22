// Blizzard::Telemetry::Fenway::Client::UserData::SerializeWithCachedSizes, as protoc wrote it in common_user_data.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_user_data.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140749330
void Blizzard::Telemetry::Fenway::Client::UserData::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.UserData)
  // optional uint32 battlenet_id = 1;
  if (has_battlenet_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(1, this->battlenet_id(), output);
  }

  // optional string account_region = 2;
  if (has_account_region()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->account_region(), output);
  }

  // optional string country = 3;
  if (has_country()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->country(), output);
  }

  // optional uint32 preferred_region = 4;
  if (has_preferred_region()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(4, this->preferred_region(), output);
  }

  // optional string platform_name = 5;
  if (has_platform_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      5, this->platform_name(), output);
  }

  // optional uint64 game_account_id = 6;
  if (has_game_account_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(6, this->game_account_id(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.UserData)
}
