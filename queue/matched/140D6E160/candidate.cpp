// Blizzard::Telemetry::Fenway::Client::ItemDropped::GetMetadata, as protoc wrote it in item_dropped.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_dropped.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* ItemDropped_descriptor_;   // 0x0000000141F64CE8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemDropped_reflection_;   // 0x0000000141F64CE0
void protobuf_AssignDescriptorsOnce();   // 0x0000000140D6D490
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140D6E160
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::ItemDropped::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ItemDropped_descriptor_;
  metadata.reflection = ItemDropped_reflection_;
  return metadata;
}
