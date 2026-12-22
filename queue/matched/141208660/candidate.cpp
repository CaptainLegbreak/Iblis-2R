// bgs::protocol::leaderboard::v1::client::Rank::GetMetadata, as protoc wrote it in leaderboard_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/leaderboard_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace leaderboard {
namespace v1 {
namespace client {
extern const ::google::protobuf::Descriptor* Rank_descriptor_;   // 0x0000000141F66F50
extern const ::google::protobuf::internal::GeneratedMessageReflection* Rank_reflection_;   // 0x0000000141F66F58
void protobuf_AssignDescriptorsOnce();   // 0x0000000141206020
}  // namespace client
}  // namespace v1
}  // namespace leaderboard
}  // namespace protocol
}  // namespace bgs

// 0x0000000141208660
::google::protobuf::Metadata bgs::protocol::leaderboard::v1::client::Rank::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = Rank_descriptor_;
  metadata.reflection = Rank_reflection_;
  return metadata;
}
