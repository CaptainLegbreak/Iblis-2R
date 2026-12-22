// bgs::protocol::challenge::v1::ChallengeExternalRequest::GetMetadata, as protoc wrote it in challenge_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/challenge_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace challenge {
namespace v1 {
extern const ::google::protobuf::Descriptor* ChallengeExternalRequest_descriptor_;   // 0x0000000141F67EE8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChallengeExternalRequest_reflection_;   // 0x0000000141F67EF0
void protobuf_AssignDescriptorsOnce();   // 0x00000001412C1A20
}  // namespace v1
}  // namespace challenge
}  // namespace protocol
}  // namespace bgs

// 0x00000001412C2290
::google::protobuf::Metadata bgs::protocol::challenge::v1::ChallengeExternalRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ChallengeExternalRequest_descriptor_;
  metadata.reflection = ChallengeExternalRequest_reflection_;
  return metadata;
}
