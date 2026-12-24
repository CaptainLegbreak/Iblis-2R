// Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated::GetMetadata, as protoc wrote it in client_keybindings_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_keybindings_updated.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* KeybindingsUpdated_descriptor_;   // 0x0000000141E09168
extern const ::google::protobuf::internal::GeneratedMessageReflection* KeybindingsUpdated_reflection_;   // 0x0000000141E09148
void protobuf_AssignDescriptorsOnce();   // 0x00000001406C80C0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x00000001406C9DD0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::KeybindingsUpdated::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = KeybindingsUpdated_descriptor_;
  metadata.reflection = KeybindingsUpdated_reflection_;
  return metadata;
}
