// Blizzard::Telemetry::Fenway::Client::ItemPickedUp::GetMetadata, as protoc wrote it in item_picked_up.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_picked_up.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* ItemPickedUp_descriptor_;   // 0x0000000141F64CB0
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemPickedUp_reflection_;   // 0x0000000141F64CC0
void protobuf_AssignDescriptorsOnce();   // 0x0000000140D6B4B0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140D6C180
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::ItemPickedUp::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ItemPickedUp_descriptor_;
  metadata.reflection = ItemPickedUp_reflection_;
  return metadata;
}
