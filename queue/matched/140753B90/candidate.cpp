// Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings::MergeFrom, as protoc wrote it in settings_game_online_creation.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_online_creation.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140753B90
#line 480 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\settings_game_online_creation.pb.cc"
void Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const OnlineGameCreationSettings* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const OnlineGameCreationSettings*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
