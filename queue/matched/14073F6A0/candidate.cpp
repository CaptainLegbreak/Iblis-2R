// Blizzard::Telemetry::Fenway::Client::Level::GetMetadata, as protoc wrote it in common_game_context.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_game_context.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* Level_descriptor_;   // 0x0000000141EF8438
extern const ::google::protobuf::internal::GeneratedMessageReflection* Level_reflection_;   // 0x0000000141EF8448
void protobuf_AssignDescriptorsOnce();   // 0x000000014073E8F0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x000000014073F6A0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::Level::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = Level_descriptor_;
  metadata.reflection = Level_reflection_;
  return metadata;
}
