// bgs::protocol::SDKServiceOptions::GetMetadata, as protoc wrote it in service_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/service_options.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* SDKServiceOptions_descriptor_;   // 0x0000000141F67EA8
extern const ::google::protobuf::internal::GeneratedMessageReflection* SDKServiceOptions_reflection_;   // 0x0000000141F67EB0
void protobuf_AssignDescriptorsOnce();   // 0x00000001412BD420
}  // namespace protocol
}  // namespace bgs

// 0x00000001412BEF60
::google::protobuf::Metadata bgs::protocol::SDKServiceOptions::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SDKServiceOptions_descriptor_;
  metadata.reflection = SDKServiceOptions_reflection_;
  return metadata;
}
