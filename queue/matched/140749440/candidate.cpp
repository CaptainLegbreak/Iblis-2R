// Blizzard::Telemetry::Fenway::Client::UserData::SerializeWithCachedSizesToArray, as protoc wrote it in common_user_data.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt32
#define IBLIS_KEPT_String
#define IBLIS_KEPT_UInt64
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "common_user_data.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "common_user_data.ltcg.h"

// 0x0000000140749440
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::UserData::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.UserData)
  // optional uint32 battlenet_id = 1;
  if (has_battlenet_id()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(1, this->battlenet_id(), target);
  }

  // optional string account_region = 2;
  if (has_account_region()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        2, this->account_region(), target);
  }

  // optional string country = 3;
  if (has_country()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        3, this->country(), target);
  }

  // optional uint32 preferred_region = 4;
  if (has_preferred_region()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(4, this->preferred_region(), target);
  }

  // optional string platform_name = 5;
  if (has_platform_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        5, this->platform_name(), target);
  }

  // optional uint64 game_account_id = 6;
  if (has_game_account_id()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(6, this->game_account_id(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.UserData)
  return target;
}
