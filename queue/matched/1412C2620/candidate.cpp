// bgs::protocol::challenge::v1::ChallengeExternalResult::GetMetadata, as protoc wrote it in challenge_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/challenge_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace challenge {
namespace v1 {
extern const ::google::protobuf::Descriptor* ChallengeExternalResult_descriptor_;   // 0x0000000141F67EF8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChallengeExternalResult_reflection_;   // 0x0000000141F67ED8
void protobuf_AssignDescriptorsOnce();   // 0x00000001412C1A20
}  // namespace v1
}  // namespace challenge
}  // namespace protocol
}  // namespace bgs

// 0x00000001412C2620
::google::protobuf::Metadata bgs::protocol::challenge::v1::ChallengeExternalResult::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ChallengeExternalResult_descriptor_;
  metadata.reflection = ChallengeExternalResult_reflection_;
  return metadata;
}
