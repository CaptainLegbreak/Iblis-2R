// Blizzard::Telemetry::Fenway::Client::D2RServicesLoginAttempt::GetMetadata, as protoc wrote it in network_d2rservices_login_attempt.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "network_d2rservices_login_attempt.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* D2RServicesLoginAttempt_descriptor_;   // 0x0000000141EF81C0
extern const ::google::protobuf::internal::GeneratedMessageReflection* D2RServicesLoginAttempt_reflection_;   // 0x0000000141EF81D0
void protobuf_AssignDescriptorsOnce();   // 0x0000000140718E00
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140719BB0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::D2RServicesLoginAttempt::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = D2RServicesLoginAttempt_descriptor_;
  metadata.reflection = D2RServicesLoginAttempt_reflection_;
  return metadata;
}
