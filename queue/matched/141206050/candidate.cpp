// bgs::protocol::authentication::v2::client::LogonQueueState::GetMetadata, as protoc wrote it in authentication_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/authentication_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace authentication {
namespace v2 {
namespace client {
extern const ::google::protobuf::Descriptor* LogonQueueState_descriptor_;   // 0x0000000141E78840
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogonQueueState_reflection_;   // 0x0000000141E78828
void protobuf_AssignDescriptorsOnce();   // 0x00000001412037B0
}  // namespace client
}  // namespace v2
}  // namespace authentication
}  // namespace protocol
}  // namespace bgs

// 0x0000000141206050
::google::protobuf::Metadata bgs::protocol::authentication::v2::client::LogonQueueState::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = LogonQueueState_descriptor_;
  metadata.reflection = LogonQueueState_reflection_;
  return metadata;
}
