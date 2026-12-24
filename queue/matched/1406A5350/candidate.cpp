// Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext::GetMetadata, as protoc wrote it in client_game_closed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_game_closed.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* GameClientClosed_ClosingContext_descriptor_;   // 0x0000000141E08F48
extern const ::google::protobuf::internal::GeneratedMessageReflection* GameClientClosed_ClosingContext_reflection_;   // 0x0000000141E08F40
void protobuf_AssignDescriptorsOnce();   // 0x00000001406A4310
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x00000001406A5350
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = GameClientClosed_ClosingContext_descriptor_;
  metadata.reflection = GameClientClosed_ClosingContext_reflection_;
  return metadata;
}
