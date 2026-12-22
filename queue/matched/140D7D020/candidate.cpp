// Blizzard::Telemetry::Fenway::Client::PerformanceDecreaseUpdate::MergeFrom, as protoc wrote it in performance_decrease_update.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "performance_decrease_update.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140D7D020
#line 1218 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\performance_decrease_update.pb.cc"
void Blizzard::Telemetry::Fenway::Client::PerformanceDecreaseUpdate::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const PerformanceDecreaseUpdate* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const PerformanceDecreaseUpdate*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
