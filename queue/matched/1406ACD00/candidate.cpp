// Blizzard::Telemetry::Fenway::Client::GameClientOpened::GetMetadata, as protoc wrote it in client_game_opened.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_game_opened.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* GameClientOpened_descriptor_;   // 0x0000000141E08F90
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameClientOpened_reflection_;   // 0x0000000141E08F88
void protobuf_AssignDescriptorsOnce();   // 0x00000001406AA320
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x00000001406ACD00
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::GameClientOpened::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GameClientOpened_descriptor_;
  metadata.reflection = GameClientOpened_reflection_;
  return metadata;
}
