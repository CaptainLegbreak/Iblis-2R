// bgs::protocol::config::RPCMethodConfig::GetMetadata, as protoc wrote it in rpc_config.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/rpc_config.pb.h"
#include "google/protobuf/generated_message_reflection.h"
#include "google/protobuf/reflection_ops.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace config {
extern const ::google::protobuf::Descriptor* RPCMethodConfig_descriptor_;   // 0x0000000141F677A0
extern const ::google::protobuf::internal::GeneratedMessageReflection* RPCMethodConfig_reflection_;   // 0x0000000141F677B0
void protobuf_AssignDescriptorsOnce();   // 0x0000000141266C90
}  // namespace config
}  // namespace protocol
}  // namespace bgs

// 0x0000000141268870
::google::protobuf::Metadata bgs::protocol::config::RPCMethodConfig::GetMetadata() const {
  protobuf_AssignDescriptorsOnce();
  ::google::protobuf::Metadata metadata;
  metadata.descriptor = RPCMethodConfig_descriptor_;
  metadata.reflection = RPCMethodConfig_reflection_;
  return metadata;
}
