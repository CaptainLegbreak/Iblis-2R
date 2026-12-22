// Blizzard::Telemetry::Fenway::Client::AutoMapSettings::MergeFrom, as protoc wrote it in settings_game_automap.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_automap.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140751980
#line 501 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\settings_game_automap.pb.cc"
void Blizzard::Telemetry::Fenway::Client::AutoMapSettings::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const AutoMapSettings* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const AutoMapSettings*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
