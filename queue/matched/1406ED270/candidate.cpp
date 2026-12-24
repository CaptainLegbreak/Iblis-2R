// Blizzard::Telemetry::Fenway::Client::InventoryState::GetMetadata, as protoc wrote it in common_inventory_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_inventory_state.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* InventoryState_descriptor_;   // 0x0000000141E093E8
extern const ::google::protobuf::internal::GeneratedMessageReflection* InventoryState_reflection_;   // 0x0000000141E09400
void protobuf_AssignDescriptorsOnce();   // 0x00000001406EB4D0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x00000001406ED270
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::InventoryState::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = InventoryState_descriptor_;
  metadata.reflection = InventoryState_reflection_;
  return metadata;
}
