// Blizzard::Telemetry::Fenway::Client::GameClientOpened::MergeFrom, as protoc wrote it in client_game_opened.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_game_opened.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014071C4B0
#line 1163 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\client_game_opened.pb.cc"
void Blizzard::Telemetry::Fenway::Client::GameClientOpened::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const GameClientOpened* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const GameClientOpened*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
