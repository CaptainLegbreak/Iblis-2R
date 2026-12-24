// bgs::protocol::account::v1::GameAccountSessionNotification::GetMetadata, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
extern const ::google::protobuf::Descriptor* GameAccountSessionNotification_descriptor_;   // 0x0000000141E77DA8
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountSessionNotification_reflection_;   // 0x0000000141E77D40
void protobuf_AssignDescriptorsOnce();   // 0x0000000141188530
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

// 0x00000001411965C0
::google::protobuf::Metadata bgs::protocol::account::v1::GameAccountSessionNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GameAccountSessionNotification_descriptor_;
  metadata.reflection = GameAccountSessionNotification_reflection_;
  return metadata;
}
