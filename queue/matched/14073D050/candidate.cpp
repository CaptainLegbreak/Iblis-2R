// Blizzard::Telemetry::Fenway::Client::ItemSold::GetMetadata, as protoc wrote it in item_sold.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_sold.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* ItemSold_descriptor_;   // 0x0000000141EF8408
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemSold_reflection_;   // 0x0000000141EF8418
void protobuf_AssignDescriptorsOnce();   // 0x000000014073C300
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x000000014073D050
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::ItemSold::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ItemSold_descriptor_;
  metadata.reflection = ItemSold_reflection_;
  return metadata;
}
