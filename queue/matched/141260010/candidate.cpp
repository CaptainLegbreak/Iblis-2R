// bgs::protocol::recent_players::v1::client::SubscribeResponse::GetMetadata, as protoc wrote it in recent_players_service.pb.cc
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
extern const ::google::protobuf::Descriptor* SubscribeResponse_descriptor_;   // 0x0000000141F676E8
extern const ::google::protobuf::internal::GeneratedMessageReflection* SubscribeResponse_reflection_;   // 0x0000000141F676E0
void protobuf_AssignDescriptorsOnce();   // 0x000000014125EF40
}  // namespace client
}  // namespace v1
}  // namespace recent_players
}  // namespace protocol
}  // namespace bgs

// 0x0000000141260010
::google::protobuf::Metadata bgs::protocol::recent_players::v1::client::SubscribeResponse::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SubscribeResponse_descriptor_;
  metadata.reflection = SubscribeResponse_reflection_;
  return metadata;
}
