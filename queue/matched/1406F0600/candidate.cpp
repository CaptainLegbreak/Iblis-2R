// Blizzard::Telemetry::Fenway::Client::AttackerState::GetMetadata, as protoc wrote it in common_attacker_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_attacker_state.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* AttackerState_descriptor_;   // 0x0000000141E09410
extern const ::google::protobuf::internal::GeneratedMessageReflection* AttackerState_reflection_;   // 0x0000000141E09408
void protobuf_AssignDescriptorsOnce();   // 0x00000001406EDAB0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x00000001406F0600
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::AttackerState::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = AttackerState_descriptor_;
  metadata.reflection = AttackerState_reflection_;
  return metadata;
}
