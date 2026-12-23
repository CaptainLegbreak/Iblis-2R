// Blizzard::Telemetry::Fenway::Client::SettingsUpdated::SerializeWithCachedSizesToArray, as protoc wrote it in client_settings_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_KEPT_Bool
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "client_settings_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::UserData>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::UserData& value, uint8* target);   // 0x00000001407131E0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// client_settings_updated.pb.cc, inlined here by link-time code generation
__forceinline ::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::SettingsUpdated_SettingOption::SerializeWithCachedSizesToArray(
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

// 0x000000014071E7B0
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::SettingsUpdated::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.SettingsUpdated)
  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
  if (has_user_data()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->user_data(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.SettingsUpdated.SettingOption setting_option = 2;
  if (has_setting_option()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->setting_option(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.SettingsUpdated)
  return target;
}
