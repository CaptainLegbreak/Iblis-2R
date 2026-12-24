// Blizzard::Telemetry::Fenway::Client::ItemSocketed::GetMetadata, as protoc wrote it in item_socketed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_socketed.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* ItemSocketed_descriptor_;   // 0x0000000141E75AC8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemSocketed_reflection_;   // 0x0000000141E75AB8
void protobuf_AssignDescriptorsOnce();   // 0x0000000140CEBFE0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140CECCB0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::ItemSocketed::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ItemSocketed_descriptor_;
  metadata.reflection = ItemSocketed_reflection_;
  return metadata;
}
