// Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext::MergeFrom, as protoc wrote it in client_game_closed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_game_closed.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140714CF0
#line 462 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\client_game_closed.pb.cc"
void Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const GameClientClosed_ClosingContext* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const GameClientClosed_ClosingContext*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
