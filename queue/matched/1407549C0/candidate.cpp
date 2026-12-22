// Blizzard::Telemetry::Fenway::Client::MemoryDetails::MergeFrom, as protoc wrote it in settings_system_memory.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_system_memory.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001407549C0
#line 275 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\settings_system_memory.pb.cc"
void Blizzard::Telemetry::Fenway::Client::MemoryDetails::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const MemoryDetails* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const MemoryDetails*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
