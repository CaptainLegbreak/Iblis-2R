// Blizzard::Telemetry::Fenway::Client::AccessibilitySettings::MergeFrom, as protoc wrote it in settings_game_accessibility.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_accessibility.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001407559A0
#line 431 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\settings_game_accessibility.pb.cc"
void Blizzard::Telemetry::Fenway::Client::AccessibilitySettings::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const AccessibilitySettings* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const AccessibilitySettings*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
