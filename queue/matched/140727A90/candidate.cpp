// Blizzard::Telemetry::Fenway::Client::ActUpdated::GetMetadata, as protoc wrote it in game_act_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_act_updated.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* ActUpdated_descriptor_;   // 0x0000000141EF8298
extern const ::google::protobuf::internal::GeneratedMessageReflection* ActUpdated_reflection_;   // 0x0000000141EF82B0
void protobuf_AssignDescriptorsOnce();   // 0x0000000140725B20
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140727A90
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::ActUpdated::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ActUpdated_descriptor_;
  metadata.reflection = ActUpdated_reflection_;
  return metadata;
}
