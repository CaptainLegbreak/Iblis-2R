// Blizzard::Telemetry::Fenway::Client::CompletedRespec::GetMetadata, as protoc wrote it in game_completed_respec.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_completed_respec.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* CompletedRespec_descriptor_;   // 0x0000000141F64C78
extern const ::google::protobuf::internal::GeneratedMessageReflection* CompletedRespec_reflection_;   // 0x0000000141F64C60
void protobuf_AssignDescriptorsOnce();   // 0x0000000140D67620
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140D692D0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::CompletedRespec::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = CompletedRespec_descriptor_;
  metadata.reflection = CompletedRespec_reflection_;
  return metadata;
}
