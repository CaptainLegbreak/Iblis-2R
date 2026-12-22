// Blizzard::Telemetry::Fenway::Client::GameClientClosed::GetMetadata, as protoc wrote it in client_game_closed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_game_closed.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* GameClientClosed_descriptor_;   // 0x0000000141EF81B8
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameClientClosed_reflection_;   // 0x0000000141EF81A0
void protobuf_AssignDescriptorsOnce();   // 0x0000000140714010
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140716DD0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::GameClientClosed::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GameClientClosed_descriptor_;
  metadata.reflection = GameClientClosed_reflection_;
  return metadata;
}
