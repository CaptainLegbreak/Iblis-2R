// Blizzard::Telemetry::Fenway::Client::LevelLandmarkReached::MergeFrom, as protoc wrote it in game_level_landmark_reached.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_level_landmark_reached.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140D75390
#line 509 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\game_level_landmark_reached.pb.cc"
void Blizzard::Telemetry::Fenway::Client::LevelLandmarkReached::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const LevelLandmarkReached* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const LevelLandmarkReached*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
