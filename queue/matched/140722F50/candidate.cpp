// Blizzard::Telemetry::Fenway::Client::QuestUpdate_QuestProgressDetails::MergeFrom, as protoc wrote it in game_quest_update.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_quest_update.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140722F50
#line 525 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\game_quest_update.pb.cc"
void Blizzard::Telemetry::Fenway::Client::QuestUpdate_QuestProgressDetails::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const QuestUpdate_QuestProgressDetails* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const QuestUpdate_QuestProgressDetails*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
