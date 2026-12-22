// bgs::protocol::session::v1::SessionUpdatedNotification::GetMetadata, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v1 {
extern const ::google::protobuf::Descriptor* SessionUpdatedNotification_descriptor_;   // 0x0000000141F668F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionUpdatedNotification_reflection_;   // 0x0000000141F667D0
void protobuf_AssignDescriptorsOnce();   // 0x00000001411B5FD0
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

// 0x00000001411C0610
::google::protobuf::Metadata bgs::protocol::session::v1::SessionUpdatedNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SessionUpdatedNotification_descriptor_;
  metadata.reflection = SessionUpdatedNotification_reflection_;
  return metadata;
}
