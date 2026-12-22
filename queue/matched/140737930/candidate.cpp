// Blizzard::Telemetry::Fenway::Client::ItemTransmogrified::GetMetadata, as protoc wrote it in item_transmogrified.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_transmogrified.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* ItemTransmogrified_descriptor_;   // 0x0000000141EF83A0
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemTransmogrified_reflection_;   // 0x0000000141EF83A8
void protobuf_AssignDescriptorsOnce();   // 0x00000001407366B0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140737930
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::ItemTransmogrified::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ItemTransmogrified_descriptor_;
  metadata.reflection = ItemTransmogrified_reflection_;
  return metadata;
}
