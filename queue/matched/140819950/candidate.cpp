// Blizzard::Telemetry::FileOptions::GetMetadata, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
extern const ::google::protobuf::Descriptor* FileOptions_descriptor_;   // 0x0000000141EFC118
extern const ::google::protobuf::internal::GeneratedMessageReflection* FileOptions_reflection_;   // 0x0000000141EFC130
void protobuf_AssignDescriptorsOnce();   // 0x0000000140818A00
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140819950
::google::protobuf::Metadata Blizzard::Telemetry::FileOptions::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = FileOptions_descriptor_;
  metadata.reflection = FileOptions_reflection_;
  return metadata;
}
