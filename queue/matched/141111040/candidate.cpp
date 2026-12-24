// bgs::protocol::presence::v1::PresenceState::GetMetadata, as protoc wrote it in presence_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/presence_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace presence {
namespace v1 {
extern const ::google::protobuf::Descriptor* PresenceState_descriptor_;   // 0x0000000141E77260
extern const ::google::protobuf::internal::GeneratedMessageReflection* PresenceState_reflection_;   // 0x0000000141E77298
void protobuf_AssignDescriptorsOnce();   // 0x000000014110E140
}  // namespace v1
}  // namespace presence
}  // namespace protocol
}  // namespace bgs

// 0x0000000141111040
::google::protobuf::Metadata bgs::protocol::presence::v1::PresenceState::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = PresenceState_descriptor_;
  metadata.reflection = PresenceState_reflection_;
  return metadata;
}
