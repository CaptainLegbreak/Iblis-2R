// Blizzard::Telemetry::Fenway::Client::SkillPointUsed::GetMetadata, as protoc wrote it in game_skill_point_used.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_skill_point_used.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* SkillPointUsed_descriptor_;   // 0x0000000141F64D58
extern const ::google::protobuf::internal::GeneratedMessageReflection* SkillPointUsed_reflection_;   // 0x0000000141F64D60
void protobuf_AssignDescriptorsOnce();   // 0x0000000140D71440
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140D733C0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::SkillPointUsed::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SkillPointUsed_descriptor_;
  metadata.reflection = SkillPointUsed_reflection_;
  return metadata;
}
