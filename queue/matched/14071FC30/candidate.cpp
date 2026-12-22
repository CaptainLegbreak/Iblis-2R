// Blizzard::Telemetry::Fenway::Client::D2RServiceDisconnect::GetMetadata, as protoc wrote it in network_d2rservices_disconnect.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "network_d2rservices_disconnect.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* D2RServiceDisconnect_descriptor_;   // 0x0000000141EF8238
extern const ::google::protobuf::internal::GeneratedMessageReflection* D2RServiceDisconnect_reflection_;   // 0x0000000141EF8230
void protobuf_AssignDescriptorsOnce();   // 0x000000014071EF70
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x000000014071FC30
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::D2RServiceDisconnect::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = D2RServiceDisconnect_descriptor_;
  metadata.reflection = D2RServiceDisconnect_reflection_;
  return metadata;
}
