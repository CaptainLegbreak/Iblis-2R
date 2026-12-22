// Blizzard::Telemetry::Fenway::Client::StatEntry::MergeFrom, as protoc wrote it in common_stat_entry.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_stat_entry.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140758A90
#line 375 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\common_stat_entry.pb.cc"
void Blizzard::Telemetry::Fenway::Client::StatEntry::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const StatEntry* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const StatEntry*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
