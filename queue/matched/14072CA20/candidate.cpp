// Blizzard::Telemetry::Fenway::Client::LoadingScreenUpdated::GetMetadata, as protoc wrote it in client_loading_screen_updated.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_loading_screen_updated.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* LoadingScreenUpdated_descriptor_;   // 0x0000000141EF8310
extern const ::google::protobuf::internal::GeneratedMessageReflection* LoadingScreenUpdated_reflection_;   // 0x0000000141EF8300
void protobuf_AssignDescriptorsOnce();   // 0x000000014072B8B0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x000000014072CA20
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::LoadingScreenUpdated::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = LoadingScreenUpdated_descriptor_;
  metadata.reflection = LoadingScreenUpdated_reflection_;
  return metadata;
}
