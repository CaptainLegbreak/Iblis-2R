// bgs::protocol::session::v1::SessionGameTimeWarningNotification::GetMetadata, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v1 {
extern const ::google::protobuf::Descriptor* SessionGameTimeWarningNotification_descriptor_;   // 0x0000000141E77628
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionGameTimeWarningNotification_reflection_;   // 0x0000000141E77600
void protobuf_AssignDescriptorsOnce();   // 0x0000000141131910
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

// 0x000000014113C8E0
::google::protobuf::Metadata bgs::protocol::session::v1::SessionGameTimeWarningNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SessionGameTimeWarningNotification_descriptor_;
  metadata.reflection = SessionGameTimeWarningNotification_reflection_;
  return metadata;
}
