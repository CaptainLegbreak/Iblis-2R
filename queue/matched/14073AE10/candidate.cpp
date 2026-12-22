// Blizzard::Telemetry::Fenway::Client::ItemBought::GetMetadata, as protoc wrote it in item_bought.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_bought.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* ItemBought_descriptor_;   // 0x0000000141EF83E8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemBought_reflection_;   // 0x0000000141EF83D8
void protobuf_AssignDescriptorsOnce();   // 0x0000000140739D60
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x000000014073AE10
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::ItemBought::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ItemBought_descriptor_;
  metadata.reflection = ItemBought_reflection_;
  return metadata;
}
