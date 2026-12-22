// Blizzard::Telemetry::Fenway::Client::MouseClick::MergeFrom, as protoc wrote it in client_mouse_click.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_mouse_click.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001407447F0
#line 513 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\client_mouse_click.pb.cc"
void Blizzard::Telemetry::Fenway::Client::MouseClick::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const MouseClick* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const MouseClick*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
