// bgs::protocol::BGSServiceOptions::GetMetadata, as protoc wrote it in service_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/service_options.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* BGSServiceOptions_descriptor_;   // 0x0000000141F67E98
extern const ::google::protobuf::internal::GeneratedMessageReflection* BGSServiceOptions_reflection_;   // 0x0000000141F67EB8
void protobuf_AssignDescriptorsOnce();   // 0x00000001412BD420
}  // namespace protocol
}  // namespace bgs

// 0x00000001412BE8F0
::google::protobuf::Metadata bgs::protocol::BGSServiceOptions::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = BGSServiceOptions_descriptor_;
  metadata.reflection = BGSServiceOptions_reflection_;
  return metadata;
}
