// bgs::protocol::recent_players::v1::client::RecentPlayerOptions::GetMetadata, as protoc wrote it in recent_players_types.pb.cc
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
extern const ::google::protobuf::Descriptor* RecentPlayerOptions_descriptor_;   // 0x0000000141E778D8
extern const ::google::protobuf::internal::GeneratedMessageReflection* RecentPlayerOptions_reflection_;   // 0x0000000141E77920
void protobuf_AssignDescriptorsOnce();   // 0x00000001411548B0
}  // namespace client
}  // namespace v1
}  // namespace recent_players
}  // namespace protocol
}  // namespace bgs

// 0x0000000141156330
::google::protobuf::Metadata bgs::protocol::recent_players::v1::client::RecentPlayerOptions::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = RecentPlayerOptions_descriptor_;
  metadata.reflection = RecentPlayerOptions_reflection_;
  return metadata;
}
