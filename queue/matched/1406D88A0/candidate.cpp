// Blizzard::Telemetry::Fenway::Client::PlayerReport::GetMetadata, as protoc wrote it in player_report.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "player_report.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* PlayerReport_descriptor_;   // 0x0000000141E09278
extern const ::google::protobuf::internal::GeneratedMessageReflection* PlayerReport_reflection_;   // 0x0000000141E09268
void protobuf_AssignDescriptorsOnce();   // 0x00000001406D7750
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x00000001406D88A0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::PlayerReport::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = PlayerReport_descriptor_;
  metadata.reflection = PlayerReport_reflection_;
  return metadata;
}
