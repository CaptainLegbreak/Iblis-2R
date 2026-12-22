// Blizzard::Telemetry::Fenway::Client::ItemConsumed::GetMetadata, as protoc wrote it in item_consumed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_consumed.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* ItemConsumed_descriptor_;   // 0x0000000141F64C58
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemConsumed_reflection_;   // 0x0000000141F64C48
void protobuf_AssignDescriptorsOnce();   // 0x0000000140D66530
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140D67200
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::ItemConsumed::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ItemConsumed_descriptor_;
  metadata.reflection = ItemConsumed_reflection_;
  return metadata;
}
