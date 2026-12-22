// Blizzard::Telemetry::Fenway::Client::BGSDisconnect::MergeFrom, as protoc wrote it in network_bgs_disconnect.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "network_bgs_disconnect.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140721940
#line 375 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\network_bgs_disconnect.pb.cc"
void Blizzard::Telemetry::Fenway::Client::BGSDisconnect::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const BGSDisconnect* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const BGSDisconnect*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
