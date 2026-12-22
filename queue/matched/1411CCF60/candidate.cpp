// bgs::protocol::authentication::v1::LogonResult::GetMetadata, as protoc wrote it in authentication_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/authentication_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace authentication {
namespace v1 {
extern const ::google::protobuf::Descriptor* LogonResult_descriptor_;   // 0x0000000141F66A58
extern const ::google::protobuf::internal::GeneratedMessageReflection* LogonResult_reflection_;   // 0x0000000141F669C0
void protobuf_AssignDescriptorsOnce();   // 0x00000001411C9580
}  // namespace v1
}  // namespace authentication
}  // namespace protocol
}  // namespace bgs

// 0x00000001411CCF60
::google::protobuf::Metadata bgs::protocol::authentication::v1::LogonResult::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = LogonResult_descriptor_;
  metadata.reflection = LogonResult_reflection_;
  return metadata;
}
