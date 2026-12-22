// Blizzard::Telemetry::Fenway::Client::SkillPointUsed::MergeFrom, as protoc wrote it in game_skill_point_used.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_skill_point_used.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140D73000
#line 805 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\game_skill_point_used.pb.cc"
void Blizzard::Telemetry::Fenway::Client::SkillPointUsed::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const SkillPointUsed* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const SkillPointUsed*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
