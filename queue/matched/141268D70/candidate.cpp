// bgs::protocol::config::RPCMeterConfig::SerializeWithCachedSizes, as protoc wrote it in rpc_config.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/rpc_config.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141268D70
void bgs::protocol::config::RPCMeterConfig::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.config.RPCMeterConfig)
  // repeated .bgs.protocol.config.RPCMethodConfig method = 1;
  for (int i = 0; i < this->method_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->method(i), output);
  }

  // optional uint32 income_per_second = 2 [default = 1];
  if (has_income_per_second()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(2, this->income_per_second(), output);
  }

  // optional uint32 initial_balance = 3;
  if (has_initial_balance()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(3, this->initial_balance(), output);
  }

  // optional uint32 cap_balance = 4;
  if (has_cap_balance()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(4, this->cap_balance(), output);
  }

  // optional float startup_period = 5;
  if (has_startup_period()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(5, this->startup_period(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.config.RPCMeterConfig)
}
