// Blizzard::Telemetry::Fenway::Client::SettingsUpdated_SettingOption::~SettingsUpdated_SettingOption, as protoc wrote it in client_settings_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_settings_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"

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
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::SettingsUpdated_SettingOption::~SettingsUpdated_SettingOption() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.SettingsUpdated.SettingOption)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::SettingsUpdated_SettingOption::SettingsUpdated_SettingOption() {}

// 0x000000014071D530 thunk vdtor:Blizzard::Telemetry::Fenway::Client::SettingsUpdated_SettingOption
