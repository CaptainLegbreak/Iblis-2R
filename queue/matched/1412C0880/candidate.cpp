// bgs::protocol::BGSMethodOptions::ByteSize, as protoc wrote it in method_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/method_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412C0880
int bgs::protocol::BGSMethodOptions::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32 id = 1;
    if (has_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->id());
    }

    // optional .bgs.protocol.ClientIdentityRoutingType client_identity_routing = 2;
    if (has_client_identity_routing()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(this->client_identity_routing());
    }

    // optional bool enable_fanout = 3;
    if (has_enable_fanout()) {
      total_size += 1 + 1;
    }

    // optional string legacy_fanout_replacement = 4;
    if (has_legacy_fanout_replacement()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->legacy_fanout_replacement());
    }

    // optional string forward_key = 5;
    if (has_forward_key()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->forward_key());
    }

    // optional bool idempotent = 6;
    if (has_idempotent()) {
      total_size += 1 + 1;
    }

    // optional bool handle_destination_unreachable = 7;
    if (has_handle_destination_unreachable()) {
      total_size += 1 + 1;
    }

    // optional string custom_region_resolver = 8;
    if (has_custom_region_resolver()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->custom_region_resolver());
    }

  }
  if (_has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    // optional bool explicit_region_routing = 9;
    if (has_explicit_region_routing()) {
      total_size += 1 + 1;
    }

    // optional bool obsolete = 10;
    if (has_obsolete()) {
      total_size += 1 + 1;
    }

    // optional .bgs.protocol.ClientRegisterMethodType client_register_type = 11;
    if (has_client_register_type()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(this->client_register_type());
    }

    // optional string forward_key_proto_file = 12;
    if (has_forward_key_proto_file()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->forward_key_proto_file());
    }

    // optional string forward_shard_name = 13;
    if (has_forward_shard_name()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->forward_shard_name());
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
