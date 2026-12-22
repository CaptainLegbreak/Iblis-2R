// Blizzard::Telemetry::Fenway::Client::SettingsUpdated_SettingOption::MergeFrom, as protoc wrote it in client_settings_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_settings_updated.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014071DE50
#line 451 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\client_settings_updated.pb.cc"
void Blizzard::Telemetry::Fenway::Client::SettingsUpdated_SettingOption::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const SettingsUpdated_SettingOption* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const SettingsUpdated_SettingOption*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
