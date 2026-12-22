// Blizzard::Telemetry::Fenway::Client::MouseClick::GetMetadata, as protoc wrote it in client_mouse_click.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_mouse_click.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* MouseClick_descriptor_;   // 0x0000000141EF8498
extern const ::google::protobuf::internal::GeneratedMessageReflection* MouseClick_reflection_;   // 0x0000000141EF84A0
void protobuf_AssignDescriptorsOnce();   // 0x00000001407439E0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140744B20
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::MouseClick::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = MouseClick_descriptor_;
  metadata.reflection = MouseClick_reflection_;
  return metadata;
}
