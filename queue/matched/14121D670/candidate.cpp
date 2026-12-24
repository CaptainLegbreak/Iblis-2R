// bgs::protocol::session::v1::SessionState::GetMetadata, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v1 {
extern const ::google::protobuf::Descriptor* SessionState_descriptor_;   // 0x0000000141E78A40
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionState_reflection_;   // 0x0000000141E78A08
void protobuf_AssignDescriptorsOnce();   // 0x000000014121B5F0
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

// 0x000000014121D670
::google::protobuf::Metadata bgs::protocol::session::v1::SessionState::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SessionState_descriptor_;
  metadata.reflection = SessionState_reflection_;
  return metadata;
}
