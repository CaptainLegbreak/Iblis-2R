// Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged_SegmentDetails::MergeFrom, as protoc wrote it in game_player_activity_changed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_player_activity_changed.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140D69DB0
#line 381 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\game_player_activity_changed.pb.cc"
void Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged_SegmentDetails::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const PlayerActivityChanged_SegmentDetails* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const PlayerActivityChanged_SegmentDetails*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
