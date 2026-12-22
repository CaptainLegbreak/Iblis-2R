// Blizzard::Telemetry::Fenway::Client::PlayerReport::MergeFrom, as protoc wrote it in player_report.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "player_report.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140748280
#line 427 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\player_report.pb.cc"
void Blizzard::Telemetry::Fenway::Client::PlayerReport::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const PlayerReport* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const PlayerReport*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
