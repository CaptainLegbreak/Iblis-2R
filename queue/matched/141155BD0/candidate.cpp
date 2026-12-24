// bgs::protocol::recent_players::v1::client::AddRecentPlayersOptions::GetMetadata, as protoc wrote it in recent_players_types.pb.cc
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
extern const ::google::protobuf::Descriptor* AddRecentPlayersOptions_descriptor_;   // 0x0000000141E77928
extern const ::google::protobuf::internal::GeneratedMessageReflection* AddRecentPlayersOptions_reflection_;   // 0x0000000141E77930
void protobuf_AssignDescriptorsOnce();   // 0x00000001411548B0
}  // namespace client
}  // namespace v1
}  // namespace recent_players
}  // namespace protocol
}  // namespace bgs

// 0x0000000141155BD0
::google::protobuf::Metadata bgs::protocol::recent_players::v1::client::AddRecentPlayersOptions::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = AddRecentPlayersOptions_descriptor_;
  metadata.reflection = AddRecentPlayersOptions_reflection_;
  return metadata;
}
