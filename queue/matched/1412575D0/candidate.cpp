// bgs::protocol::ViewMarker::GetMetadata, as protoc wrote it in event_view_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/event_view_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* ViewMarker_descriptor_;   // 0x0000000141F67608
extern const ::google::protobuf::internal::GeneratedMessageReflection* ViewMarker_reflection_;   // 0x0000000141F67620
void protobuf_AssignDescriptorsOnce();   // 0x0000000141256720
}  // namespace protocol
}  // namespace bgs

// 0x00000001412575D0
::google::protobuf::Metadata bgs::protocol::ViewMarker::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ViewMarker_descriptor_;
  metadata.reflection = ViewMarker_reflection_;
  return metadata;
}
