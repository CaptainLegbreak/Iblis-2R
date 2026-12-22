// Blizzard::Telemetry::LogMessageOptions::MergeFrom, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014081ACE0
#line 1232 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\package_cache\\telemetry-standard-messages-blizzard\\1.0.1\\src\\telemetry_extensions.pb.cc"
void Blizzard::Telemetry::LogMessageOptions::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const LogMessageOptions* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const LogMessageOptions*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
