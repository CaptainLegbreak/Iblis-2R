// Blizzard::Telemetry::Fenway::Client::D2RServiceDisconnect::MergeFrom, as protoc wrote it in network_d2rservices_disconnect.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "network_d2rservices_disconnect.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014071F940
#line 376 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\network_d2rservices_disconnect.pb.cc"
void Blizzard::Telemetry::Fenway::Client::D2RServiceDisconnect::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const D2RServiceDisconnect* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const D2RServiceDisconnect*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
