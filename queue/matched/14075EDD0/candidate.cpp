// Blizzard::Telemetry::Fenway::Client::UniqueBonusState::GetMetadata, as protoc wrote it in common_attacker_state.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_attacker_state.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* UniqueBonusState_descriptor_;   // 0x0000000141EF8690
extern const ::google::protobuf::internal::GeneratedMessageReflection* UniqueBonusState_reflection_;   // 0x0000000141EF8688
void protobuf_AssignDescriptorsOnce();   // 0x000000014075D7B0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x000000014075EDD0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::UniqueBonusState::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = UniqueBonusState_descriptor_;
  metadata.reflection = UniqueBonusState_reflection_;
  return metadata;
}
