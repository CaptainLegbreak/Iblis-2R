// Blizzard::Telemetry::Fenway::Client::SettingsUpdated_SettingOption::SerializeWithCachedSizes, as protoc wrote it in client_settings_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_settings_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014071DB90
void Blizzard::Telemetry::Fenway::Client::SettingsUpdated_SettingOption::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.SettingsUpdated.SettingOption)
  // optional string option_name = 1;
  if (has_option_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->option_name(), output);
  }

  // optional string old_value = 2;
  if (has_old_value()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->old_value(), output);
  }

  // optional string new_value = 3;
  if (has_new_value()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->new_value(), output);
  }

  // optional bool in_frontend = 4;
  if (has_in_frontend()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(4, this->in_frontend(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.SettingsUpdated.SettingOption)
}
