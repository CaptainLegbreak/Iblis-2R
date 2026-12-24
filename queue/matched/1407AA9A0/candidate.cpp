// Blizzard::Telemetry::FieldOptions::GetMetadata, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
extern const ::google::protobuf::Descriptor* FieldOptions_descriptor_;   // 0x0000000141E0CE90
extern const ::google::protobuf::internal::GeneratedMessageReflection* FieldOptions_reflection_;   // 0x0000000141E0CEB8
void protobuf_AssignDescriptorsOnce();   // 0x00000001407A78E0
}  // namespace Telemetry
}  // namespace Blizzard

// 0x00000001407AA9A0
::google::protobuf::Metadata Blizzard::Telemetry::FieldOptions::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = FieldOptions_descriptor_;
  metadata.reflection = FieldOptions_reflection_;
  return metadata;
}
