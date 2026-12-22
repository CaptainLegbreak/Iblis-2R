// Blizzard::Telemetry::Fenway::Client::ItemImbued::GetMetadata, as protoc wrote it in item_imbued.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_imbued.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* ItemImbued_descriptor_;   // 0x0000000141F64C40
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemImbued_reflection_;   // 0x0000000141F64C30
void protobuf_AssignDescriptorsOnce();   // 0x0000000140D653C0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140D662A0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::ItemImbued::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ItemImbued_descriptor_;
  metadata.reflection = ItemImbued_reflection_;
  return metadata;
}
