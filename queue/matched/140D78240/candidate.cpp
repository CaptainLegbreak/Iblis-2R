// Blizzard::Telemetry::Fenway::Client::UserReportV4::GetMetadata, as protoc wrote it in user_report_V4.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "user_report_V4.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* UserReportV4_descriptor_;   // 0x0000000141F64DA0
extern const ::google::protobuf::internal::GeneratedMessageReflection* UserReportV4_reflection_;   // 0x0000000141F64DA8
void protobuf_AssignDescriptorsOnce();   // 0x0000000140D759B0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140D78240
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::UserReportV4::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = UserReportV4_descriptor_;
  metadata.reflection = UserReportV4_reflection_;
  return metadata;
}
