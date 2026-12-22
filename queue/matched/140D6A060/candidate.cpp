// Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged_SegmentDetails::GetMetadata, as protoc wrote it in game_player_activity_changed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_player_activity_changed.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* PlayerActivityChanged_SegmentDetails_descriptor_;   // 0x0000000141F64C88
extern const ::google::protobuf::internal::GeneratedMessageReflection* PlayerActivityChanged_SegmentDetails_reflection_;   // 0x0000000141F64CA8
void protobuf_AssignDescriptorsOnce();   // 0x0000000140D696D0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140D6A060
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged_SegmentDetails::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = PlayerActivityChanged_SegmentDetails_descriptor_;
  metadata.reflection = PlayerActivityChanged_SegmentDetails_reflection_;
  return metadata;
}
