// Blizzard::Telemetry::Fenway::Client::CpuDetails::GetMetadata, as protoc wrote it in settings_system_cpu.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_system_cpu.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* CpuDetails_descriptor_;   // 0x0000000141EF8548
extern const ::google::protobuf::internal::GeneratedMessageReflection* CpuDetails_reflection_;   // 0x0000000141EF8550
void protobuf_AssignDescriptorsOnce();   // 0x000000014074F950
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140750A40
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::CpuDetails::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = CpuDetails_descriptor_;
  metadata.reflection = CpuDetails_reflection_;
  return metadata;
}
