// bgs::protocol::authentication::v2::client::ExternalChallengeNotification::GetMetadata, as protoc wrote it in authentication_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/authentication_listener.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace authentication {
namespace v2 {
namespace client {
extern const ::google::protobuf::Descriptor* ExternalChallengeNotification_descriptor_;   // 0x0000000141F67AC0
extern const ::google::protobuf::internal::GeneratedMessageReflection* ExternalChallengeNotification_reflection_;   // 0x0000000141F67AC8
void protobuf_AssignDescriptorsOnce();   // 0x000000014128B130
}  // namespace client
}  // namespace v2
}  // namespace authentication
}  // namespace protocol
}  // namespace bgs

// 0x000000014128D000
::google::protobuf::Metadata bgs::protocol::authentication::v2::client::ExternalChallengeNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ExternalChallengeNotification_descriptor_;
  metadata.reflection = ExternalChallengeNotification_reflection_;
  return metadata;
}
