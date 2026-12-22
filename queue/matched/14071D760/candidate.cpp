// Blizzard::Telemetry::Fenway::Client::SettingsUpdated_SettingOption::Clear, as protoc wrote it in client_settings_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "client_settings_updated.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014071D760
void Blizzard::Telemetry::Fenway::Client::SettingsUpdated_SettingOption::Clear() {
  if (_has_bits_[0 / 32] & 15) {
    if (has_option_name()) {
      if (option_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        option_name_->clear();
      }
    }
    if (has_old_value()) {
      if (old_value_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        old_value_->clear();
      }
    }
    if (has_new_value()) {
      if (new_value_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        new_value_->clear();
      }
    }
    in_frontend_ = false;
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
