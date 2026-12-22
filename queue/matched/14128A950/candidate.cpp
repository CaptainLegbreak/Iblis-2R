// bgs::protocol::authentication::v2::client::LogonRecord::GetMetadata, as protoc wrote it in authentication_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/authentication_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace authentication {
namespace v2 {
namespace client {
extern const ::google::protobuf::Descriptor* LogonRecord_descriptor_;   // 0x0000000141F67A80
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogonRecord_reflection_;   // 0x0000000141F67AA0
void protobuf_AssignDescriptorsOnce();   // 0x0000000141288300
}  // namespace client
}  // namespace v2
}  // namespace authentication
}  // namespace protocol
}  // namespace bgs

// 0x000000014128A950
::google::protobuf::Metadata bgs::protocol::authentication::v2::client::LogonRecord::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = LogonRecord_descriptor_;
  metadata.reflection = LogonRecord_reflection_;
  return metadata;
}
