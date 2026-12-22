// Blizzard::Telemetry::Fenway::Client::GameEnded::MergeFrom, as protoc wrote it in game_ended.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_ended.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014072AFF0
#line 799 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\game_ended.pb.cc"
void Blizzard::Telemetry::Fenway::Client::GameEnded::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const GameEnded* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const GameEnded*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
