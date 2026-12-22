// bgs::protocol::presence::v1::SubscribeNotification::GetMetadata, as protoc wrote it in presence_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/presence_listener.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace presence {
namespace v1 {
extern const ::google::protobuf::Descriptor* SubscribeNotification_descriptor_;   // 0x0000000141F67D88
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeNotification_reflection_;   // 0x0000000141F67D80
void protobuf_AssignDescriptorsOnce();   // 0x00000001412ADF60
}  // namespace v1
}  // namespace presence
}  // namespace protocol
}  // namespace bgs

// 0x00000001412AECC0
::google::protobuf::Metadata bgs::protocol::presence::v1::SubscribeNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SubscribeNotification_descriptor_;
  metadata.reflection = SubscribeNotification_reflection_;
  return metadata;
}
