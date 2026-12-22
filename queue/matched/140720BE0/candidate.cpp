// Blizzard::Telemetry::Fenway::Client::BGSUtilQueryAttempt::MergeFrom, as protoc wrote it in network_bgs_util_query_attempt.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "network_bgs_util_query_attempt.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140720BE0
#line 476 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\network_bgs_util_query_attempt.pb.cc"
void Blizzard::Telemetry::Fenway::Client::BGSUtilQueryAttempt::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const BGSUtilQueryAttempt* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const BGSUtilQueryAttempt*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
