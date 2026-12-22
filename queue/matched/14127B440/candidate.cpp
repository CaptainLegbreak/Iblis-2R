// bgs::protocol::account::v2::GameAccountHandle::GetMetadata, as protoc wrote it in game_account_handle.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/game_account_handle.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v2 {
extern const ::google::protobuf::Descriptor* GameAccountHandle_descriptor_;   // 0x0000000141F67930
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameAccountHandle_reflection_;   // 0x0000000141F67940
void protobuf_AssignDescriptorsOnce();   // 0x000000014127A900
}  // namespace v2
}  // namespace account
}  // namespace protocol
}  // namespace bgs

// 0x000000014127B440
::google::protobuf::Metadata bgs::protocol::account::v2::GameAccountHandle::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GameAccountHandle_descriptor_;
  metadata.reflection = GameAccountHandle_reflection_;
  return metadata;
}
