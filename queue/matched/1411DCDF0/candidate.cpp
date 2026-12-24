// bgs::protocol::recent_players::v1::client::ClearRecentPlayersRequest::GetMetadata, as protoc wrote it in recent_players_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/recent_players_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace recent_players {
namespace v1 {
namespace client {
extern const ::google::protobuf::Descriptor* ClearRecentPlayersRequest_descriptor_;   // 0x0000000141E78498
extern const ::google::protobuf::internal::GeneratedMessageReflection* ClearRecentPlayersRequest_reflection_;   // 0x0000000141E784B0
void protobuf_AssignDescriptorsOnce();   // 0x00000001411DA5A0
}  // namespace client
}  // namespace v1
}  // namespace recent_players
}  // namespace protocol
}  // namespace bgs

// 0x00000001411DCDF0
::google::protobuf::Metadata bgs::protocol::recent_players::v1::client::ClearRecentPlayersRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ClearRecentPlayersRequest_descriptor_;
  metadata.reflection = ClearRecentPlayersRequest_reflection_;
  return metadata;
}
