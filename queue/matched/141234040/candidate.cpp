// bgs::protocol::recent_players::v1::client::RecentPlayersRemovedNotification::GetMetadata, as protoc wrote it in recent_players_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/recent_players_listener.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace recent_players {
namespace v1 {
namespace client {
extern const ::google::protobuf::Descriptor* RecentPlayersRemovedNotification_descriptor_;   // 0x0000000141E78BA8
extern const ::google::protobuf::internal::GeneratedMessageReflection* RecentPlayersRemovedNotification_reflection_;   // 0x0000000141E78B98
void protobuf_AssignDescriptorsOnce();   // 0x0000000141233320
}  // namespace client
}  // namespace v1
}  // namespace recent_players
}  // namespace protocol
}  // namespace bgs

// 0x0000000141234040
::google::protobuf::Metadata bgs::protocol::recent_players::v1::client::RecentPlayersRemovedNotification::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = RecentPlayersRemovedNotification_descriptor_;
  metadata.reflection = RecentPlayersRemovedNotification_reflection_;
  return metadata;
}
