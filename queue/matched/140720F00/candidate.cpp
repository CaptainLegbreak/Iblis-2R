// Blizzard::Telemetry::Fenway::Client::BGSUtilQueryAttempt::GetMetadata, as protoc wrote it in network_bgs_util_query_attempt.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "network_bgs_util_query_attempt.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* BGSUtilQueryAttempt_descriptor_;   // 0x0000000141EF8250
extern const ::google::protobuf::internal::GeneratedMessageReflection* BGSUtilQueryAttempt_reflection_;   // 0x0000000141EF8240
void protobuf_AssignDescriptorsOnce();   // 0x000000014071FF70
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140720F00
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::BGSUtilQueryAttempt::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = BGSUtilQueryAttempt_descriptor_;
  metadata.reflection = BGSUtilQueryAttempt_reflection_;
  return metadata;
}
