// Blizzard::Telemetry::Fenway::Client::CharacterDeleted::MergeFrom, as protoc wrote it in frontend_character_deleted.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "frontend_character_deleted.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140742290
#line 465 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\frontend_character_deleted.pb.cc"
void Blizzard::Telemetry::Fenway::Client::CharacterDeleted::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const CharacterDeleted* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const CharacterDeleted*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
