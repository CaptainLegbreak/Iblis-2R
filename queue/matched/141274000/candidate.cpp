// bgs::protocol::connection::v1::ClientSdkVersionInfo::GetMetadata, as protoc wrote it in connection_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace connection {
namespace v1 {
extern const ::google::protobuf::Descriptor* ClientSdkVersionInfo_descriptor_;   // 0x0000000141F678B8
extern const ::google::protobuf::internal::GeneratedMessageReflection* ClientSdkVersionInfo_reflection_;   // 0x0000000141F678C0
void protobuf_AssignDescriptorsOnce();   // 0x0000000141272A10
}  // namespace v1
}  // namespace connection
}  // namespace protocol
}  // namespace bgs

// 0x0000000141274000
::google::protobuf::Metadata bgs::protocol::connection::v1::ClientSdkVersionInfo::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ClientSdkVersionInfo_descriptor_;
  metadata.reflection = ClientSdkVersionInfo_reflection_;
  return metadata;
}
