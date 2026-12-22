// Blizzard::Telemetry::LogFieldOptions::GetMetadata, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
extern const ::google::protobuf::Descriptor* LogFieldOptions_descriptor_;   // 0x0000000141EFC140
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogFieldOptions_reflection_;   // 0x0000000141EFC148
void protobuf_AssignDescriptorsOnce();   // 0x0000000140818A00
}  // namespace Telemetry
}  // namespace Blizzard

// 0x000000014081BDA0
::google::protobuf::Metadata Blizzard::Telemetry::LogFieldOptions::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = LogFieldOptions_descriptor_;
  metadata.reflection = LogFieldOptions_reflection_;
  return metadata;
}
