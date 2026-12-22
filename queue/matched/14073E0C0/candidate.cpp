// Blizzard::Telemetry::Fenway::Client::CharacterDetails::MergeFrom, as protoc wrote it in common_character_details.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_character_details.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014073E0C0
#line 465 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\common_character_details.pb.cc"
void Blizzard::Telemetry::Fenway::Client::CharacterDetails::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const CharacterDetails* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const CharacterDetails*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
