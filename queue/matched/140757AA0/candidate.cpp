// Blizzard::Telemetry::Fenway::Client::GameplaySettings::MergeFrom, as protoc wrote it in settings_game_gameplay.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_gameplay.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140757AA0
#line 395 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\settings_game_gameplay.pb.cc"
void Blizzard::Telemetry::Fenway::Client::GameplaySettings::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const GameplaySettings* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const GameplaySettings*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
