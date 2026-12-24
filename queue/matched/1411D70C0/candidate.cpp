// bgs::protocol::whisper::v1::AdvanceViewTimeRequest::GetMetadata, as protoc wrote it in whisper_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_service.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace whisper {
namespace v1 {
extern const ::google::protobuf::Descriptor* AdvanceViewTimeRequest_descriptor_;   // 0x0000000141E78438
extern const ::google::protobuf::internal::GeneratedMessageReflection* AdvanceViewTimeRequest_reflection_;   // 0x0000000141E78458
void protobuf_AssignDescriptorsOnce();   // 0x00000001411D3660
}  // namespace v1
}  // namespace whisper
}  // namespace protocol
}  // namespace bgs

// 0x00000001411D70C0
::google::protobuf::Metadata bgs::protocol::whisper::v1::AdvanceViewTimeRequest::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = AdvanceViewTimeRequest_descriptor_;
  metadata.reflection = AdvanceViewTimeRequest_reflection_;
  return metadata;
}
