// bgs::protocol::leaderboard::v1::client::Score::GetMetadata, as protoc wrote it in leaderboard_types.pb.cc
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
extern const ::google::protobuf::Descriptor* Score_descriptor_;   // 0x0000000141F66F68
extern const ::google::protobuf::internal::GeneratedMessageReflection* Score_reflection_;   // 0x0000000141F66F70
void protobuf_AssignDescriptorsOnce();   // 0x0000000141206020
}  // namespace client
}  // namespace v1
}  // namespace leaderboard
}  // namespace protocol
}  // namespace bgs

// 0x0000000141206D60
::google::protobuf::Metadata bgs::protocol::leaderboard::v1::client::Score::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = Score_descriptor_;
  metadata.reflection = Score_reflection_;
  return metadata;
}
