// bgs::protocol::authentication::v1::GenerateWebCredentialsResponse::GetMetadata, as protoc wrote it in authentication_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/authentication_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace authentication {
namespace v1 {
extern const ::google::protobuf::Descriptor* GenerateWebCredentialsResponse_descriptor_;   // 0x0000000141E777D8
extern const ::google::protobuf::internal::GeneratedMessageReflection* GenerateWebCredentialsResponse_reflection_;   // 0x0000000141E77768
void protobuf_AssignDescriptorsOnce();   // 0x0000000141144E20
}  // namespace v1
}  // namespace authentication
}  // namespace protocol
}  // namespace bgs

// 0x000000014114AA00
::google::protobuf::Metadata bgs::protocol::authentication::v1::GenerateWebCredentialsResponse::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GenerateWebCredentialsResponse_descriptor_;
  metadata.reflection = GenerateWebCredentialsResponse_reflection_;
  return metadata;
}
