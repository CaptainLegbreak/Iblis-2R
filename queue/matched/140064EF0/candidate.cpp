// Blizzard::Telemetry::Fenway::Client::SettingsUpdated::mutable_setting_option, as protoc wrote it in client_settings_updated.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_SettingsUpdated_setting_option
#include "client_settings_updated.pb.h"
#include "client_settings_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SettingsUpdated_SettingOption* SettingsUpdated_SettingOption_default_instance_;   // 0x0000000141DDCD48
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::SettingsUpdated_SettingOption::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  option_name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  old_value_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  new_value_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  in_frontend_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::SettingsUpdated_SettingOption::SettingsUpdated_SettingOption()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.SettingsUpdated.SettingOption)
}

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::SettingsUpdated_SettingOption::SharedDtor() {
  if (option_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete option_name_;
  }
  if (old_value_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete old_value_;
  }
  if (new_value_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete new_value_;
  }
  if (this != SettingsUpdated_SettingOption_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::SettingsUpdated_SettingOption::~SettingsUpdated_SettingOption() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.SettingsUpdated.SettingOption)
  SharedDtor();
}

// 0x0000000140064EF0
::Blizzard::Telemetry::Fenway::Client::SettingsUpdated_SettingOption* Blizzard::Telemetry::Fenway::Client::SettingsUpdated::mutable_setting_option() {
  set_has_setting_option();
  if (setting_option_ == NULL) setting_option_ = new ::Blizzard::Telemetry::Fenway::Client::SettingsUpdated_SettingOption;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.SettingsUpdated.setting_option)
  return setting_option_;
}
