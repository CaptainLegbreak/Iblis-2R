// bgs::protocol::session::v2::client::SessionVariables::GetMetadata, as protoc wrote it in session_types.pb.cc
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
extern const ::google::protobuf::Descriptor* SessionVariables_descriptor_;   // 0x0000000141F67A00
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionVariables_reflection_;   // 0x0000000141F67978
void protobuf_AssignDescriptorsOnce();   // 0x000000014127C1E0
}  // namespace client
}  // namespace v2
}  // namespace session
}  // namespace protocol
}  // namespace bgs

// 0x0000000141282320
::google::protobuf::Metadata bgs::protocol::session::v2::client::SessionVariables::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SessionVariables_descriptor_;
  metadata.reflection = SessionVariables_reflection_;
  return metadata;
}
