// Blizzard::Telemetry::Fenway::Client::GameClientOpened_OpeningContext::MergeFrom, as protoc wrote it in client_game_opened.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_game_opened.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014071A9E0
#line 367 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\client_game_opened.pb.cc"
void Blizzard::Telemetry::Fenway::Client::GameClientOpened_OpeningContext::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const GameClientOpened_OpeningContext* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const GameClientOpened_OpeningContext*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
