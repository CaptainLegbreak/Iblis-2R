// bgs::protocol::session::v1::SessionQueueUpdatedNotification::GetMetadata, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v1 {
extern const ::google::protobuf::Descriptor* SessionQueueUpdatedNotification_descriptor_;   // 0x0000000141F668B8
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionQueueUpdatedNotification_reflection_;   // 0x0000000141F668B0
void protobuf_AssignDescriptorsOnce();   // 0x00000001411B5FD0
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

// 0x00000001411C19E0
::google::protobuf::Metadata bgs::protocol::session::v1::SessionQueueUpdatedNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SessionQueueUpdatedNotification_descriptor_;
  metadata.reflection = SessionQueueUpdatedNotification_reflection_;
  return metadata;
}
