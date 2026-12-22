// Blizzard::Telemetry::Fenway::Client::CharacterDeleted::GetMetadata, as protoc wrote it in frontend_character_deleted.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "frontend_character_deleted.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* CharacterDeleted_descriptor_;   // 0x0000000141EF8460
extern const ::google::protobuf::internal::GeneratedMessageReflection* CharacterDeleted_reflection_;   // 0x0000000141EF8470
void protobuf_AssignDescriptorsOnce();   // 0x0000000140741540
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x00000001407425E0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::CharacterDeleted::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = CharacterDeleted_descriptor_;
  metadata.reflection = CharacterDeleted_reflection_;
  return metadata;
}
