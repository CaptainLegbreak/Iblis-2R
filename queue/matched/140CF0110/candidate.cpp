// Blizzard::Telemetry::Fenway::Client::LobbyActivityChanged::GetMetadata, as protoc wrote it in frontend_lobby_activity_changed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "frontend_lobby_activity_changed.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* LobbyActivityChanged_descriptor_;   // 0x0000000141E75B00
extern const ::google::protobuf::internal::GeneratedMessageReflection* LobbyActivityChanged_reflection_;   // 0x0000000141E75AF8
void protobuf_AssignDescriptorsOnce();   // 0x0000000140CEF550
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140CF0110
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::LobbyActivityChanged::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = LobbyActivityChanged_descriptor_;
  metadata.reflection = LobbyActivityChanged_reflection_;
  return metadata;
}
