// Blizzard::Telemetry::Fenway::Client::ActUpdated_ActSessionDetails::MergeFrom, as protoc wrote it in game_act_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_act_updated.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001407264D0
#line 380 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\game_act_updated.pb.cc"
void Blizzard::Telemetry::Fenway::Client::ActUpdated_ActSessionDetails::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const ActUpdated_ActSessionDetails* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const ActUpdated_ActSessionDetails*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
