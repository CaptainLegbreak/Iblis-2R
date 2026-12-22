// Blizzard::Telemetry::Fenway::Client::LoadingScreenUpdated::MergeFrom, as protoc wrote it in client_loading_screen_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_loading_screen_updated.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014072C6C0
#line 460 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\client_loading_screen_updated.pb.cc"
void Blizzard::Telemetry::Fenway::Client::LoadingScreenUpdated::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const LoadingScreenUpdated* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const LoadingScreenUpdated*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
