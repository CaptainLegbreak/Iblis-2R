// Blizzard::Telemetry::Fenway::Client::GameStarted::GetMetadata, as protoc wrote it in game_started.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_started.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* GameStarted_descriptor_;   // 0x0000000141EF82D0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameStarted_reflection_;   // 0x0000000141EF82C0
void protobuf_AssignDescriptorsOnce();   // 0x0000000140727F90
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x00000001407293B0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::GameStarted::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GameStarted_descriptor_;
  metadata.reflection = GameStarted_reflection_;
  return metadata;
}
