// Blizzard::Telemetry::Fenway::Client::CompletedRespec_RespecDetails::MergeFrom, as protoc wrote it in game_completed_respec.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_completed_respec.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140D67D30
#line 344 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\game_completed_respec.pb.cc"
void Blizzard::Telemetry::Fenway::Client::CompletedRespec_RespecDetails::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const CompletedRespec_RespecDetails* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const CompletedRespec_RespecDetails*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
