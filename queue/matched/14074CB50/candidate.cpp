// Blizzard::Telemetry::Fenway::Client::GlobalGameCreationSettings::MergeFrom, as protoc wrote it in settings_game_global_creation.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_global_creation.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014074CB50
#line 289 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\settings_game_global_creation.pb.cc"
void Blizzard::Telemetry::Fenway::Client::GlobalGameCreationSettings::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const GlobalGameCreationSettings* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const GlobalGameCreationSettings*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
