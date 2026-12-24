// bgs::protocol::presence::v1::RichPresenceLocalizationKey::GetMetadata, as protoc wrote it in presence_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/presence_types.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace presence {
namespace v1 {
extern const ::google::protobuf::Descriptor* RichPresenceLocalizationKey_descriptor_;   // 0x0000000141E77270
extern const ::google::protobuf::internal::GeneratedMessageReflection* RichPresenceLocalizationKey_reflection_;   // 0x0000000141E772A0
void protobuf_AssignDescriptorsOnce();   // 0x000000014110E140
}  // namespace v1
}  // namespace presence
}  // namespace protocol
}  // namespace bgs

// 0x000000014110ECC0
::google::protobuf::Metadata bgs::protocol::presence::v1::RichPresenceLocalizationKey::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = RichPresenceLocalizationKey_descriptor_;
  metadata.reflection = RichPresenceLocalizationKey_reflection_;
  return metadata;
}
