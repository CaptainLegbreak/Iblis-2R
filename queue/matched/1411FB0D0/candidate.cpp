// bgs::protocol::session::v2::client::SessionConstraint::GetMetadata, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v2 {
namespace client {
extern const ::google::protobuf::Descriptor* SessionConstraint_descriptor_;   // 0x0000000141E78758
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionConstraint_reflection_;   // 0x0000000141E786D8
void protobuf_AssignDescriptorsOnce();   // 0x00000001411F76E0
}  // namespace client
}  // namespace v2
}  // namespace session
}  // namespace protocol
}  // namespace bgs

// 0x00000001411FB0D0
::google::protobuf::Metadata bgs::protocol::session::v2::client::SessionConstraint::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SessionConstraint_descriptor_;
  metadata.reflection = SessionConstraint_reflection_;
  return metadata;
}
