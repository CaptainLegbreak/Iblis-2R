// Blizzard::Telemetry::Fenway::Client::ItemDetails::GetMetadata, as protoc wrote it in common_item_detailed_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_item_detailed_state.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* ItemDetails_descriptor_;   // 0x0000000141EF8388
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemDetails_reflection_;   // 0x0000000141EF8390
void protobuf_AssignDescriptorsOnce();   // 0x0000000140732E50
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140735B40
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::ItemDetails::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ItemDetails_descriptor_;
  metadata.reflection = ItemDetails_reflection_;
  return metadata;
}
