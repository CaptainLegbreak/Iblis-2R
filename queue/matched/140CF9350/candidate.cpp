// Blizzard::Telemetry::Fenway::Client::PerformanceDecreaseUpdate::GetMetadata, as protoc wrote it in performance_decrease_update.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "performance_decrease_update.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* PerformanceDecreaseUpdate_descriptor_;   // 0x0000000141E75B70
extern const ::google::protobuf::internal::GeneratedMessageReflection* PerformanceDecreaseUpdate_reflection_;   // 0x0000000141E75B78
void protobuf_AssignDescriptorsOnce();   // 0x0000000140CF6B90
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140CF9350
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::PerformanceDecreaseUpdate::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = PerformanceDecreaseUpdate_descriptor_;
  metadata.reflection = PerformanceDecreaseUpdate_reflection_;
  return metadata;
}
