// Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated_KeybindingCommand::MergeFrom, as protoc wrote it in client_keybindings_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_keybindings_updated.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140738AE0
#line 457 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_4_0\\windows\\generated\\protobuf\\D2Proto\\client_keybindings_updated.pb.cc"
void Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated_KeybindingCommand::MergeFrom(const ::google::protobuf::Message& from) {
  GOOGLE_CHECK_NE(&from, this);
  const KeybindingsUpdated_KeybindingCommand* source =
    ::google::protobuf::internal::dynamic_cast_if_available<const KeybindingsUpdated_KeybindingCommand*>(
      &from);
  if (source == NULL) {
    ::google::protobuf::internal::ReflectionOps::Merge(from, this);
  } else {
    MergeFrom(*source);
  }
}
