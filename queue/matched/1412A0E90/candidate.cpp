// bgs::protocol::session::v1::SessionOptions::GetMetadata, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v1 {
extern const ::google::protobuf::Descriptor* SessionOptions_descriptor_;   // 0x0000000141F67C50
extern const ::google::protobuf::internal::GeneratedMessageReflection* SessionOptions_reflection_;   // 0x0000000141F67CB8
void protobuf_AssignDescriptorsOnce();   // 0x00000001412A0140
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

// 0x00000001412A0E90
::google::protobuf::Metadata bgs::protocol::session::v1::SessionOptions::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = SessionOptions_descriptor_;
  metadata.reflection = SessionOptions_reflection_;
  return metadata;
}
