// Blizzard::Telemetry::Fenway::Client::GameContext::GetMetadata, as protoc wrote it in common_game_context.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_game_context.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* GameContext_descriptor_;   // 0x0000000141EF8458
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameContext_reflection_;   // 0x0000000141EF8450
void protobuf_AssignDescriptorsOnce();   // 0x000000014073E8F0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x00000001407412B0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::GameContext::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GameContext_descriptor_;
  metadata.reflection = GameContext_reflection_;
  return metadata;
}
