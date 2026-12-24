// Blizzard::Telemetry::Fenway::Client::QuestUpdate::GetMetadata, as protoc wrote it in game_quest_update.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_quest_update.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* QuestUpdate_descriptor_;   // 0x0000000141E09010
extern const ::google::protobuf::internal::GeneratedMessageReflection* QuestUpdate_reflection_;   // 0x0000000141E09018
void protobuf_AssignDescriptorsOnce();   // 0x00000001406B2510
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x00000001406B47F0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::QuestUpdate::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = QuestUpdate_descriptor_;
  metadata.reflection = QuestUpdate_reflection_;
  return metadata;
}
