// Blizzard::Telemetry::Fenway::Client::UserReportV4::MergeFrom, as protoc wrote it in user_report_V4.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "user_report_V4.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140D77BF0
#line 963 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\user_report_V4.pb.cc"
void Blizzard::Telemetry::Fenway::Client::UserReportV4::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const UserReportV4* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const UserReportV4*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
