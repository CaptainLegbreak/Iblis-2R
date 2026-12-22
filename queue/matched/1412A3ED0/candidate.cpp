// bgs::protocol::session::v1::IgrId::GetMetadata, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v1 {
extern const ::google::protobuf::Descriptor* IgrId_descriptor_;   // 0x0000000141F67CA0
extern const ::google::protobuf::internal::GeneratedMessageReflection* IgrId_reflection_;   // 0x0000000141F67CA8
void protobuf_AssignDescriptorsOnce();   // 0x00000001412A0140
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

// 0x00000001412A3ED0
::google::protobuf::Metadata bgs::protocol::session::v1::IgrId::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = IgrId_descriptor_;
  metadata.reflection = IgrId_reflection_;
  return metadata;
}
