// Blizzard::Telemetry::Fenway::Client::GpuDetails::GetMetadata, as protoc wrote it in settings_system_gpu.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_system_gpu.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* GpuDetails_descriptor_;   // 0x0000000141EF85D8
extern const ::google::protobuf::internal::GeneratedMessageReflection* GpuDetails_reflection_;   // 0x0000000141EF85E0
void protobuf_AssignDescriptorsOnce();   // 0x0000000140755F30
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140756EB0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::GpuDetails::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GpuDetails_descriptor_;
  metadata.reflection = GpuDetails_reflection_;
  return metadata;
}
