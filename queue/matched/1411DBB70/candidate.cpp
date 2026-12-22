// bgs::protocol::recent_players::v1::client::RecentPlayer::GetMetadata, as protoc wrote it in recent_players_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/recent_players_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace recent_players {
namespace v1 {
namespace client {
extern const ::google::protobuf::Descriptor* RecentPlayer_descriptor_;   // 0x0000000141F66B88
extern const ::google::protobuf::internal::GeneratedMessageReflection* RecentPlayer_reflection_;   // 0x0000000141F66B78
void protobuf_AssignDescriptorsOnce();   // 0x00000001411D90F0
}  // namespace client
}  // namespace v1
}  // namespace recent_players
}  // namespace protocol
}  // namespace bgs

// 0x00000001411DBB70
::google::protobuf::Metadata bgs::protocol::recent_players::v1::client::RecentPlayer::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = RecentPlayer_descriptor_;
  metadata.reflection = RecentPlayer_reflection_;
  return metadata;
}
