// Blizzard::Telemetry::Fenway::Client::LevelLandmarkReached::GetMetadata, as protoc wrote it in game_level_landmark_reached.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_level_landmark_reached.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* LevelLandmarkReached_descriptor_;   // 0x0000000141E75B10
extern const ::google::protobuf::internal::GeneratedMessageReflection* LevelLandmarkReached_reflection_;   // 0x0000000141E75B20
void protobuf_AssignDescriptorsOnce();   // 0x0000000140CF03A0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140CF1450
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::LevelLandmarkReached::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = LevelLandmarkReached_descriptor_;
  metadata.reflection = LevelLandmarkReached_reflection_;
  return metadata;
}
