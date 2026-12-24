// bgs::protocol::leaderboard::v1::client::GetRanksByEntityRangeResponse::GetMetadata, as protoc wrote it in leaderboard_service.pb.cc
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
extern const ::google::protobuf::Descriptor* GetRanksByEntityRangeResponse_descriptor_;   // 0x0000000141E77488
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetRanksByEntityRangeResponse_reflection_;   // 0x0000000141E774C0
void protobuf_AssignDescriptorsOnce();   // 0x000000014112ACD0
}  // namespace client
}  // namespace v1
}  // namespace leaderboard
}  // namespace protocol
}  // namespace bgs

// 0x000000014112EC20
::google::protobuf::Metadata bgs::protocol::leaderboard::v1::client::GetRanksByEntityRangeResponse::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GetRanksByEntityRangeResponse_descriptor_;
  metadata.reflection = GetRanksByEntityRangeResponse_reflection_;
  return metadata;
}
