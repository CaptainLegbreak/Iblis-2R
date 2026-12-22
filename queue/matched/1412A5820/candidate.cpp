// bgs::protocol::Invitation::GetMetadata, as protoc wrote it in invitation_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/invitation_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
extern const ::google::protobuf::Descriptor* Invitation_descriptor_;   // 0x0000000141F67CD0
extern const ::google::protobuf::internal::GeneratedMessageReflection* Invitation_reflection_;   // 0x0000000141F67CC0
void protobuf_AssignDescriptorsOnce();   // 0x00000001412A4370
}  // namespace protocol
}  // namespace bgs

// 0x00000001412A5820
::google::protobuf::Metadata bgs::protocol::Invitation::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = Invitation_descriptor_;
  metadata.reflection = Invitation_reflection_;
  return metadata;
}
