// Blizzard::Telemetry::Fenway::Client::BGSDisconnect::GetMetadata, as protoc wrote it in network_bgs_disconnect.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "network_bgs_disconnect.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* BGSDisconnect_descriptor_;   // 0x0000000141EF8268
extern const ::google::protobuf::internal::GeneratedMessageReflection* BGSDisconnect_reflection_;   // 0x0000000141EF8258
void protobuf_AssignDescriptorsOnce();   // 0x0000000140721190
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140721C30
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::BGSDisconnect::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = BGSDisconnect_descriptor_;
  metadata.reflection = BGSDisconnect_reflection_;
  return metadata;
}
