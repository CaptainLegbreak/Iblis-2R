// Blizzard::Telemetry::Fenway::Client::PlayerDied_PlayerDeathDetails::MergeFrom, as protoc wrote it in game_player_died.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_player_died.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014072FF80
#line 420 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\game_player_died.pb.cc"
void Blizzard::Telemetry::Fenway::Client::PlayerDied_PlayerDeathDetails::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const PlayerDied_PlayerDeathDetails* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const PlayerDied_PlayerDeathDetails*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
