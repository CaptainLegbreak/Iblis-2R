// Blizzard::Telemetry::Fenway::Client::ItemIdentified::GetMetadata, as protoc wrote it in item_identified.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_identified.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* ItemIdentified_descriptor_;   // 0x0000000141F64D18
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemIdentified_reflection_;   // 0x0000000141F64D20
void protobuf_AssignDescriptorsOnce();   // 0x0000000140D6F350
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140D70020
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::ItemIdentified::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ItemIdentified_descriptor_;
  metadata.reflection = ItemIdentified_reflection_;
  return metadata;
}
