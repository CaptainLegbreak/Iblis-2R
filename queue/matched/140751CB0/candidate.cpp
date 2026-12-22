// Blizzard::Telemetry::Fenway::Client::AutoMapSettings::GetMetadata, as protoc wrote it in settings_game_automap.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_automap.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* AutoMapSettings_descriptor_;   // 0x0000000141EF8568
extern const ::google::protobuf::internal::GeneratedMessageReflection* AutoMapSettings_reflection_;   // 0x0000000141EF8560
void protobuf_AssignDescriptorsOnce();   // 0x0000000140750CD0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140751CB0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::AutoMapSettings::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = AutoMapSettings_descriptor_;
  metadata.reflection = AutoMapSettings_reflection_;
  return metadata;
}
