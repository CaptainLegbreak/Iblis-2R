// Blizzard::Telemetry::Fenway::Client::UserData::MergeFrom, as protoc wrote it in common_user_data.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_user_data.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001407496F0
#line 506 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\common_user_data.pb.cc"
void Blizzard::Telemetry::Fenway::Client::UserData::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const UserData* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const UserData*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
