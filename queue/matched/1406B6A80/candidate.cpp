// Blizzard::Telemetry::Fenway::Client::ActUpdated_ActSessionDetails::GetMetadata, as protoc wrote it in game_act_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_act_updated.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* ActUpdated_ActSessionDetails_descriptor_;   // 0x0000000141E09040
extern const ::google::protobuf::internal::GeneratedMessageReflection* ActUpdated_ActSessionDetails_reflection_;   // 0x0000000141E09050
void protobuf_AssignDescriptorsOnce();   // 0x00000001406B5E20
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x00000001406B6A80
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::ActUpdated_ActSessionDetails::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ActUpdated_ActSessionDetails_descriptor_;
  metadata.reflection = ActUpdated_ActSessionDetails_reflection_;
  return metadata;
}
