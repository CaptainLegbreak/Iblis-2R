// bgs::protocol::profanity::v1::WordFilter::GetMetadata, as protoc wrote it in profanity_filter_config.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/profanity_filter_config.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace profanity {
namespace v1 {
extern const ::google::protobuf::Descriptor* WordFilter_descriptor_;   // 0x0000000141E787B8
extern const ::google::protobuf::internal::GeneratedMessageReflection* WordFilter_reflection_;   // 0x0000000141E787B0
void protobuf_AssignDescriptorsOnce();   // 0x00000001411FE290
}  // namespace v1
}  // namespace profanity
}  // namespace protocol
}  // namespace bgs

// 0x00000001411FEF10
::google::protobuf::Metadata bgs::protocol::profanity::v1::WordFilter::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = WordFilter_descriptor_;
  metadata.reflection = WordFilter_reflection_;
  return metadata;
}
