// Blizzard::Telemetry::Fenway::Client::TradeTransactionCompleted::GetMetadata, as protoc wrote it in item_trade_completed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "item_trade_completed.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
extern const ::google::protobuf::Descriptor* TradeTransactionCompleted_descriptor_;   // 0x0000000141F64E00
extern const ::google::protobuf::internal::GeneratedMessageReflection* TradeTransactionCompleted_reflection_;   // 0x0000000141F64DF0
void protobuf_AssignDescriptorsOnce();   // 0x0000000140D7D8B0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

// 0x0000000140D7EBC0
::google::protobuf::Metadata Blizzard::Telemetry::Fenway::Client::TradeTransactionCompleted::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = TradeTransactionCompleted_descriptor_;
  metadata.reflection = TradeTransactionCompleted_reflection_;
  return metadata;
}
