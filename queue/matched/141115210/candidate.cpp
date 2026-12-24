// bgs::protocol::AttributeFilter::GetMetadata, as protoc wrote it in attribute_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/attribute_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* AttributeFilter_descriptor_;   // 0x0000000141E772C0
extern const ::google::protobuf::internal::GeneratedMessageReflection* AttributeFilter_reflection_;   // 0x0000000141E772C8
void protobuf_AssignDescriptorsOnce();   // 0x0000000141112A60
}  // namespace protocol
}  // namespace bgs

// 0x0000000141115210
::google::protobuf::Metadata bgs::protocol::AttributeFilter::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = AttributeFilter_descriptor_;
  metadata.reflection = AttributeFilter_reflection_;
  return metadata;
}
