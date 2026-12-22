// Blizzard::Telemetry::Fenway::Client::BGSLoginAttempt::GetMetadata, as protoc wrote it in network_bgs_login_attempt.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "network_bgs_login_attempt.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* BGSLoginAttempt_descriptor_;   // 0x0000000141EF8190
extern const ::google::protobuf::internal::GeneratedMessageReflection* BGSLoginAttempt_reflection_;   // 0x0000000141EF7188
void protobuf_AssignDescriptorsOnce();   // 0x00000001407122B0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140713090
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::BGSLoginAttempt::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = BGSLoginAttempt_descriptor_;
  metadata.reflection = BGSLoginAttempt_reflection_;
  return metadata;
}
