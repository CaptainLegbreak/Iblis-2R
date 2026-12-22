// Blizzard::Telemetry::Fenway::Client::StatEntry::GetMetadata, as protoc wrote it in common_stat_entry.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_stat_entry.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* StatEntry_descriptor_;   // 0x0000000141EF8608
extern const ::google::protobuf::internal::GeneratedMessageReflection* StatEntry_reflection_;   // 0x0000000141EF8610
void protobuf_AssignDescriptorsOnce();   // 0x0000000140758010
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140758DE0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::StatEntry::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = StatEntry_descriptor_;
  metadata.reflection = StatEntry_reflection_;
  return metadata;
}
