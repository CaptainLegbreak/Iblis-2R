// bgs::protocol::game_utilities::v2::client::GetAllValuesForAttributeRequest::GetMetadata, as protoc wrote it in game_utilities_service.pb.cc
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
extern const ::google::protobuf::Descriptor* GetAllValuesForAttributeRequest_descriptor_;   // 0x0000000141E776D8
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetAllValuesForAttributeRequest_reflection_;   // 0x0000000141E776B8
void protobuf_AssignDescriptorsOnce();   // 0x000000014113E9A0
}  // namespace client
}  // namespace v2
}  // namespace game_utilities
}  // namespace protocol
}  // namespace bgs

// 0x000000014113FE00
::google::protobuf::Metadata bgs::protocol::game_utilities::v2::client::GetAllValuesForAttributeRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GetAllValuesForAttributeRequest_descriptor_;
  metadata.reflection = GetAllValuesForAttributeRequest_reflection_;
  return metadata;
}
