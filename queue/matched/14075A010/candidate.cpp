// Blizzard::Telemetry::Fenway::Client::Skill::GetMetadata, as protoc wrote it in common_skill_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_skill_state.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* Skill_descriptor_;   // 0x0000000141EF8640
extern const ::google::protobuf::internal::GeneratedMessageReflection* Skill_reflection_;   // 0x0000000141EF8620
void protobuf_AssignDescriptorsOnce();   // 0x0000000140759160
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x000000014075A010
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::Skill::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = Skill_descriptor_;
  metadata.reflection = Skill_reflection_;
  return metadata;
}
