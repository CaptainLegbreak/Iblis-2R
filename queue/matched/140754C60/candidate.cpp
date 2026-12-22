// Blizzard::Telemetry::Fenway::Client::MemoryDetails::GetMetadata, as protoc wrote it in settings_system_memory.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_system_memory.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* MemoryDetails_descriptor_;   // 0x0000000141EF85B8
extern const ::google::protobuf::internal::GeneratedMessageReflection* MemoryDetails_reflection_;   // 0x0000000141EF85A8
void protobuf_AssignDescriptorsOnce();   // 0x00000001407542A0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140754C60
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::MemoryDetails::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = MemoryDetails_descriptor_;
  metadata.reflection = MemoryDetails_reflection_;
  return metadata;
}
