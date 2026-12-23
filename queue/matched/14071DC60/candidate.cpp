// Blizzard::Telemetry::Fenway::Client::SettingsUpdated_SettingOption::SerializeWithCachedSizesToArray, as protoc wrote it in client_settings_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_KEPT_Bool
#include "client_settings_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014071DC60
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::SettingsUpdated_SettingOption::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.SettingsUpdated.SettingOption)
  // optional string option_name = 1;
  if (has_option_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        1, this->option_name(), target);
  }

  // optional string old_value = 2;
  if (has_old_value()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        2, this->old_value(), target);
  }

  // optional string new_value = 3;
  if (has_new_value()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        3, this->new_value(), target);
  }

  // optional bool in_frontend = 4;
  if (has_in_frontend()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(4, this->in_frontend(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.SettingsUpdated.SettingOption)
  return target;
}
