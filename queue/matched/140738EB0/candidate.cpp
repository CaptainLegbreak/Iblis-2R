// Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated_KeybindingCommand::GetMetadata, as protoc wrote it in client_keybindings_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_keybindings_updated.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* KeybindingsUpdated_KeybindingCommand_descriptor_;   // 0x0000000141EF83C0
extern const ::google::protobuf::internal::GeneratedMessageReflection* KeybindingsUpdated_KeybindingCommand_reflection_;   // 0x0000000141EF83C8
void protobuf_AssignDescriptorsOnce();   // 0x0000000140737DC0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140738EB0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated_KeybindingCommand::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = KeybindingsUpdated_KeybindingCommand_descriptor_;
  metadata.reflection = KeybindingsUpdated_KeybindingCommand_reflection_;
  return metadata;
}
