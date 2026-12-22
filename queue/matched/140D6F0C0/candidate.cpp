// Blizzard::Telemetry::Fenway::Client::ItemMoved::GetMetadata, as protoc wrote it in item_moved.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_moved.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* ItemMoved_descriptor_;   // 0x0000000141F64D00
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemMoved_reflection_;   // 0x0000000141F64D08
void protobuf_AssignDescriptorsOnce();   // 0x0000000140D6E3F0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140D6F0C0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::ItemMoved::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ItemMoved_descriptor_;
  metadata.reflection = ItemMoved_reflection_;
  return metadata;
}
