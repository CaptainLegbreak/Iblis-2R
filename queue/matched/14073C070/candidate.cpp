// Blizzard::Telemetry::Fenway::Client::ItemRepaired::GetMetadata, as protoc wrote it in item_repaired.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_repaired.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* ItemRepaired_descriptor_;   // 0x0000000141EF83F8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemRepaired_reflection_;   // 0x0000000141EF8400
void protobuf_AssignDescriptorsOnce();   // 0x000000014073B0A0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x000000014073C070
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::ItemRepaired::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ItemRepaired_descriptor_;
  metadata.reflection = ItemRepaired_reflection_;
  return metadata;
}
