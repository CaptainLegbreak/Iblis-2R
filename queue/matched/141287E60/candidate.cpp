// bgs::protocol::authentication::v2::client::GenerateAuthTokenResponse::GetMetadata, as protoc wrote it in authentication_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/authentication_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace authentication {
namespace v2 {
namespace client {
extern const ::google::protobuf::Descriptor* GenerateAuthTokenResponse_descriptor_;   // 0x0000000141F67A68
extern const ::google::protobuf::internal::GeneratedMessageReflection* GenerateAuthTokenResponse_reflection_;   // 0x0000000141F67A30
void protobuf_AssignDescriptorsOnce();   // 0x00000001412861F0
}  // namespace client
}  // namespace v2
}  // namespace authentication
}  // namespace protocol
}  // namespace bgs

// 0x0000000141287E60
::google::protobuf::Metadata bgs::protocol::authentication::v2::client::GenerateAuthTokenResponse::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GenerateAuthTokenResponse_descriptor_;
  metadata.reflection = GenerateAuthTokenResponse_reflection_;
  return metadata;
}
