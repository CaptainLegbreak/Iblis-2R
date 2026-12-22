// bgs::protocol::account::v1::PlayScheduleRestriction::GetMetadata, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
extern const ::google::protobuf::Descriptor* PlayScheduleRestriction_descriptor_;   // 0x0000000141F662A0
extern const ::google::protobuf::internal::GeneratedMessageReflection* PlayScheduleRestriction_reflection_;   // 0x0000000141F664B8
void protobuf_AssignDescriptorsOnce();   // 0x0000000141173000
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

// 0x0000000141180870
::google::protobuf::Metadata bgs::protocol::account::v1::PlayScheduleRestriction::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = PlayScheduleRestriction_descriptor_;
  metadata.reflection = PlayScheduleRestriction_reflection_;
  return metadata;
}
