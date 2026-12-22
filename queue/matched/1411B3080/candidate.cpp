// bgs::protocol::leaderboard::v1::client::GetRanksByEntityRangeRequest::GetMetadata, as protoc wrote it in leaderboard_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/leaderboard_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace leaderboard {
namespace v1 {
namespace client {
extern const ::google::protobuf::Descriptor* GetRanksByEntityRangeRequest_descriptor_;   // 0x0000000141F666F0
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetRanksByEntityRangeRequest_reflection_;   // 0x0000000141F66700
void protobuf_AssignDescriptorsOnce();   // 0x00000001411AF390
}  // namespace client
}  // namespace v1
}  // namespace leaderboard
}  // namespace protocol
}  // namespace bgs

// 0x00000001411B3080
::google::protobuf::Metadata bgs::protocol::leaderboard::v1::client::GetRanksByEntityRangeRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GetRanksByEntityRangeRequest_descriptor_;
  metadata.reflection = GetRanksByEntityRangeRequest_reflection_;
  return metadata;
}
