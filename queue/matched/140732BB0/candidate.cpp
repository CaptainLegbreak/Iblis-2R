// Blizzard::Telemetry::Fenway::Client::ItemChronicleAdded::GetMetadata, as protoc wrote it in item_chronicle_added.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_chronicle_added.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* ItemChronicleAdded_descriptor_;   // 0x0000000141EF8368
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemChronicleAdded_reflection_;   // 0x0000000141EF8378
void protobuf_AssignDescriptorsOnce();   // 0x0000000140731B60
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140732BB0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::ItemChronicleAdded::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ItemChronicleAdded_descriptor_;
  metadata.reflection = ItemChronicleAdded_reflection_;
  return metadata;
}
