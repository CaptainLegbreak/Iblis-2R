// Blizzard::Telemetry::Fenway::Client::UserData::GetMetadata, as protoc wrote it in common_user_data.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_user_data.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* UserData_descriptor_;   // 0x0000000141EF84F8
extern const ::google::protobuf::internal::GeneratedMessageReflection* UserData_reflection_;   // 0x0000000141EF84E8
void protobuf_AssignDescriptorsOnce();   // 0x0000000140748830
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140749B50
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::UserData::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = UserData_descriptor_;
  metadata.reflection = UserData_reflection_;
  return metadata;
}
