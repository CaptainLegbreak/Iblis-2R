// bgs::protocol::config::RPCMethodConfig::ByteSize, as protoc wrote it in rpc_config.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/rpc_config.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141267FE0
int bgs::protocol::config::RPCMethodConfig::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string service_name = 1 [deprecated = true];
    if (has_service_name()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->service_name());
    }

    // optional string method_name = 2 [deprecated = true];
    if (has_method_name()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->method_name());
    }

    // optional uint32 fixed_call_cost = 3 [default = 1];
    if (has_fixed_call_cost()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->fixed_call_cost());
    }

    // optional uint32 fixed_packet_size = 4;
    if (has_fixed_packet_size()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->fixed_packet_size());
    }

    // optional float variable_multiplier = 5;
    if (has_variable_multiplier()) {
      total_size += 1 + 4;
    }

    // optional float multiplier = 6 [default = 1];
    if (has_multiplier()) {
      total_size += 1 + 4;
    }

    // optional uint32 rate_limit_count = 7;
    if (has_rate_limit_count()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->rate_limit_count());
    }

    // optional uint32 rate_limit_seconds = 8;
    if (has_rate_limit_seconds()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->rate_limit_seconds());
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional uint32 max_packet_size = 9;
    if (has_max_packet_size()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->max_packet_size());
    }

    // optional uint32 max_encoded_size = 10;
    if (has_max_encoded_size()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->max_encoded_size());
    }

    // optional float timeout = 11;
    if (has_timeout()) {
      total_size += 1 + 4;
    }

    // optional uint32 cap_balance = 12;
    if (has_cap_balance()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->cap_balance());
    }

    // optional float income_per_second = 13;
    if (has_income_per_second()) {
      total_size += 1 + 4;
    }

    // optional uint32 service_hash = 14;
    if (has_service_hash()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->service_hash());
    }

    // optional uint32 method_id = 15;
    if (has_method_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->method_id());
    }

  }
  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
