// bgs::protocol::game_utilities::v2::client::GetAllValuesForAttributeResponse::GetMetadata, as protoc wrote it in game_utilities_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/game_utilities_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace game_utilities {
namespace v2 {
namespace client {
extern const ::google::protobuf::Descriptor* GetAllValuesForAttributeResponse_descriptor_;   // 0x0000000141F66940
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetAllValuesForAttributeResponse_reflection_;   // 0x0000000141F66920
void protobuf_AssignDescriptorsOnce();   // 0x00000001411C3060
}  // namespace client
}  // namespace v2
}  // namespace game_utilities
}  // namespace protocol
}  // namespace bgs

// 0x00000001411C49B0
::google::protobuf::Metadata bgs::protocol::game_utilities::v2::client::GetAllValuesForAttributeResponse::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GetAllValuesForAttributeResponse_descriptor_;
  metadata.reflection = GetAllValuesForAttributeResponse_reflection_;
  return metadata;
}
