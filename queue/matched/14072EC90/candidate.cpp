// Blizzard::Telemetry::Fenway::Client::BossKilled::MergeFrom, as protoc wrote it in game_boss_killed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_boss_killed.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014072EC90
#line 852 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\game_boss_killed.pb.cc"
void Blizzard::Telemetry::Fenway::Client::BossKilled::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const BossKilled* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const BossKilled*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
