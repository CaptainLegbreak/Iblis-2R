// bgs::protocol::BGSMethodOptions::GetMetadata, as protoc wrote it in method_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/method_options.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* BGSMethodOptions_descriptor_;   // 0x0000000141F67EC8
extern const ::google::protobuf::internal::GeneratedMessageReflection* BGSMethodOptions_reflection_;   // 0x0000000141F67EC0
void protobuf_AssignDescriptorsOnce();   // 0x00000001412BF1F0
}  // namespace protocol
}  // namespace bgs

// 0x00000001412C0CD0
::google::protobuf::Metadata bgs::protocol::BGSMethodOptions::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = BGSMethodOptions_descriptor_;
  metadata.reflection = BGSMethodOptions_reflection_;
  return metadata;
}
