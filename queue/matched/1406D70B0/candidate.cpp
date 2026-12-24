// Blizzard::Telemetry::Fenway::Client::ChangedInputMethod::GetMetadata, as protoc wrote it in client_changed_input_method.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_changed_input_method.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* ChangedInputMethod_descriptor_;   // 0x0000000141E09258
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChangedInputMethod_reflection_;   // 0x0000000141E09240
void protobuf_AssignDescriptorsOnce();   // 0x00000001406D5190
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x00000001406D70B0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::ChangedInputMethod::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = ChangedInputMethod_descriptor_;
  metadata.reflection = ChangedInputMethod_reflection_;
  return metadata;
}
