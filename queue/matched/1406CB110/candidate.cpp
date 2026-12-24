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
extern const ::google::protobuf::Descriptor* ItemBought_descriptor_;   // 0x0000000141E09180
extern const ::google::protobuf::internal::GeneratedMessageReflection* ItemBought_reflection_;   // 0x0000000141E09170
void protobuf_AssignDescriptorsOnce();   // 0x00000001406CA060
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x00000001406CB110
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::ItemBought::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ItemBought_descriptor_;
  metadata.reflection = ItemBought_reflection_;
  return metadata;
}
