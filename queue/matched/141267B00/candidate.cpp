// bgs::protocol::config::RPCMethodConfig::SerializeWithCachedSizes, as protoc wrote it in rpc_config.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/rpc_config.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141267B00
void bgs::protocol::config::RPCMethodConfig::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.config.RPCMethodConfig)
  // optional string service_name = 1 [deprecated = true];
  if (has_service_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->service_name(), output);
  }

  // optional string method_name = 2 [deprecated = true];
  if (has_method_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->method_name(), output);
  }

  // optional uint32 fixed_call_cost = 3 [default = 1];
  if (has_fixed_call_cost()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(3, this->fixed_call_cost(), output);
  }

  // optional uint32 fixed_packet_size = 4;
  if (has_fixed_packet_size()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(4, this->fixed_packet_size(), output);
  }

  // optional float variable_multiplier = 5;
  if (has_variable_multiplier()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(5, this->variable_multiplier(), output);
  }

  // optional float multiplier = 6 [default = 1];
  if (has_multiplier()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(6, this->multiplier(), output);
  }

  // optional uint32 rate_limit_count = 7;
  if (has_rate_limit_count()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(7, this->rate_limit_count(), output);
  }

  // optional uint32 rate_limit_seconds = 8;
  if (has_rate_limit_seconds()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(8, this->rate_limit_seconds(), output);
  }

  // optional uint32 max_packet_size = 9;
  if (has_max_packet_size()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(9, this->max_packet_size(), output);
  }

  // optional uint32 max_encoded_size = 10;
  if (has_max_encoded_size()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(10, this->max_encoded_size(), output);
  }

  // optional float timeout = 11;
  if (has_timeout()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(11, this->timeout(), output);
  }

  // optional uint32 cap_balance = 12;
  if (has_cap_balance()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(12, this->cap_balance(), output);
  }

  // optional float income_per_second = 13;
  if (has_income_per_second()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(13, this->income_per_second(), output);
  }

  // optional uint32 service_hash = 14;
  if (has_service_hash()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(14, this->service_hash(), output);
  }

  // optional uint32 method_id = 15;
  if (has_method_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(15, this->method_id(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.config.RPCMethodConfig)
}
