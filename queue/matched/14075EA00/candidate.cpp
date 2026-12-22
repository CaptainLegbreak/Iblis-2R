// Blizzard::Telemetry::Fenway::Client::UniqueBonusState::MergeFrom, as protoc wrote it in common_attacker_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_attacker_state.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014075EA00
#line 757 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\common_attacker_state.pb.cc"
void Blizzard::Telemetry::Fenway::Client::UniqueBonusState::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const UniqueBonusState* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const UniqueBonusState*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
