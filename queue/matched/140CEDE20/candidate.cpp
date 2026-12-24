// Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails::GetMetadata, as protoc wrote it in game_skill_point_used.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_skill_point_used.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* SkillPointUsed_SkillUpdateDetails_descriptor_;   // 0x0000000141E75AD0
extern const ::google::protobuf::internal::GeneratedMessageReflection* SkillPointUsed_SkillUpdateDetails_reflection_;   // 0x0000000141E75AD8
void protobuf_AssignDescriptorsOnce();   // 0x0000000140CED170
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140CEDE20
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::SkillPointUsed_SkillUpdateDetails::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SkillPointUsed_SkillUpdateDetails_descriptor_;
  metadata.reflection = SkillPointUsed_SkillUpdateDetails_reflection_;
  return metadata;
}
