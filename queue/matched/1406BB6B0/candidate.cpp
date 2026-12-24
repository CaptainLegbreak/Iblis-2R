// Blizzard::Telemetry::Fenway::Client::GameEnded::GetMetadata, as protoc wrote it in game_ended.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_ended.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* GameEnded_descriptor_;   // 0x0000000141E09090
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameEnded_reflection_;   // 0x0000000141E09088
void protobuf_AssignDescriptorsOnce();   // 0x00000001406B9B70
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x00000001406BB6B0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::GameEnded::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GameEnded_descriptor_;
  metadata.reflection = GameEnded_reflection_;
  return metadata;
}
