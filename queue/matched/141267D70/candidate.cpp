// bgs::protocol::config::RPCMethodConfig::SerializeWithCachedSizesToArray, as protoc wrote it in rpc_config.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_KEPT_UInt32
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/rpc_config.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/rpc_config.ltcg.h"

// 0x0000000141267D70
::google::protobuf::uint8* bgs::protocol::config::RPCMethodConfig::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.config.RPCMethodConfig)
  // optional string service_name = 1 [deprecated = true];
  if (has_service_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        1, this->service_name(), target);
  }

  // optional string method_name = 2 [deprecated = true];
  if (has_method_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        2, this->method_name(), target);
  }

  // optional uint32 fixed_call_cost = 3 [default = 1];
  if (has_fixed_call_cost()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(3, this->fixed_call_cost(), target);
  }

  // optional uint32 fixed_packet_size = 4;
  if (has_fixed_packet_size()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(4, this->fixed_packet_size(), target);
  }

  // optional float variable_multiplier = 5;
  if (has_variable_multiplier()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFloatToArray(5, this->variable_multiplier(), target);
  }

  // optional float multiplier = 6 [default = 1];
  if (has_multiplier()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFloatToArray(6, this->multiplier(), target);
  }

  // optional uint32 rate_limit_count = 7;
  if (has_rate_limit_count()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(7, this->rate_limit_count(), target);
  }

  // optional uint32 rate_limit_seconds = 8;
  if (has_rate_limit_seconds()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(8, this->rate_limit_seconds(), target);
  }

  // optional uint32 max_packet_size = 9;
  if (has_max_packet_size()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(9, this->max_packet_size(), target);
  }

  // optional uint32 max_encoded_size = 10;
  if (has_max_encoded_size()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(10, this->max_encoded_size(), target);
  }

  // optional float timeout = 11;
  if (has_timeout()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFloatToArray(11, this->timeout(), target);
  }

  // optional uint32 cap_balance = 12;
  if (has_cap_balance()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(12, this->cap_balance(), target);
  }

  // optional float income_per_second = 13;
  if (has_income_per_second()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFloatToArray(13, this->income_per_second(), target);
  }

  // optional uint32 service_hash = 14;
  if (has_service_hash()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(14, this->service_hash(), target);
  }

  // optional uint32 method_id = 15;
  if (has_method_id()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(15, this->method_id(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.config.RPCMethodConfig)
  return target;
}
