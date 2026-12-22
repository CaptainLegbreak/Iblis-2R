// bgs::protocol::recent_players::v1::client::AddRecentPlayersRequest::GetMetadata, as protoc wrote it in recent_players_service.pb.cc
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
extern const ::google::protobuf::Descriptor* AddRecentPlayersRequest_descriptor_;   // 0x0000000141F676D0
extern const ::google::protobuf::internal::GeneratedMessageReflection* AddRecentPlayersRequest_reflection_;   // 0x0000000141F67740
void protobuf_AssignDescriptorsOnce();   // 0x000000014125EF40
}  // namespace client
}  // namespace v1
}  // namespace recent_players
}  // namespace protocol
}  // namespace bgs

// 0x0000000141261140
::google::protobuf::Metadata bgs::protocol::recent_players::v1::client::AddRecentPlayersRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = AddRecentPlayersRequest_descriptor_;
  metadata.reflection = AddRecentPlayersRequest_reflection_;
  return metadata;
}
