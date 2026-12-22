// bgs::protocol::profanity::v1::WordFilters::GetMetadata, as protoc wrote it in profanity_filter_config.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/profanity_filter_config.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace profanity {
namespace v1 {
extern const ::google::protobuf::Descriptor* WordFilters_descriptor_;   // 0x0000000141F67A08
extern const ::google::protobuf::internal::GeneratedMessageReflection* WordFilters_reflection_;   // 0x0000000141F67A18
void protobuf_AssignDescriptorsOnce();   // 0x0000000141282DE0
}  // namespace v1
}  // namespace profanity
}  // namespace protocol
}  // namespace bgs

// 0x0000000141284140
::google::protobuf::Metadata bgs::protocol::profanity::v1::WordFilters::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = WordFilters_descriptor_;
  metadata.reflection = WordFilters_reflection_;
  return metadata;
}
