// Blizzard::Telemetry::MessageOptions::GetMetadata, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
extern const ::google::protobuf::Descriptor* MessageOptions_descriptor_;   // 0x0000000141EFBFF8
extern const ::google::protobuf::internal::GeneratedMessageReflection* MessageOptions_reflection_;   // 0x0000000141EFC138
void protobuf_AssignDescriptorsOnce();   // 0x0000000140818A00
}  // namespace Telemetry
}  // namespace Blizzard

// 0x000000014081A720
::google::protobuf::Metadata Blizzard::Telemetry::MessageOptions::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = MessageOptions_descriptor_;
  metadata.reflection = MessageOptions_reflection_;
  return metadata;
}
