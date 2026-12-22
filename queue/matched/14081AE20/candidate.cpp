// Blizzard::Telemetry::LogMessageOptions::GetMetadata, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
extern const ::google::protobuf::Descriptor* LogMessageOptions_descriptor_;   // 0x0000000141EFC108
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogMessageOptions_reflection_;   // 0x0000000141EFC120
void protobuf_AssignDescriptorsOnce();   // 0x0000000140818A00
}  // namespace Telemetry
}  // namespace Blizzard

// 0x000000014081AE20
::google::protobuf::Metadata Blizzard::Telemetry::LogMessageOptions::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = LogMessageOptions_descriptor_;
  metadata.reflection = LogMessageOptions_reflection_;
  return metadata;
}
