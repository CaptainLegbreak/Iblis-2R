// bgs::protocol::GetEventOptions::GetMetadata, as protoc wrote it in event_view_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/event_view_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* GetEventOptions_descriptor_;   // 0x0000000141F67610
extern const ::google::protobuf::internal::GeneratedMessageReflection* GetEventOptions_reflection_;   // 0x0000000141F67600
void protobuf_AssignDescriptorsOnce();   // 0x0000000141256720
}  // namespace protocol
}  // namespace bgs

// 0x0000000141257380
::google::protobuf::Metadata bgs::protocol::GetEventOptions::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GetEventOptions_descriptor_;
  metadata.reflection = GetEventOptions_reflection_;
  return metadata;
}
