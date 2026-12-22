// bgs::protocol::session::v1::SessionIdentifier::GetMetadata, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v1 {
extern const ::google::protobuf::Descriptor* SessionIdentifier_descriptor_;   // 0x0000000141F67C90
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionIdentifier_reflection_;   // 0x0000000141F67C60
void protobuf_AssignDescriptorsOnce();   // 0x00000001412A0140
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

// 0x00000001412A2790
::google::protobuf::Metadata bgs::protocol::session::v1::SessionIdentifier::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SessionIdentifier_descriptor_;
  metadata.reflection = SessionIdentifier_reflection_;
  return metadata;
}
