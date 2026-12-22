// bgs::protocol::BGSMethodOptions::SerializeWithCachedSizes, as protoc wrote it in method_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/method_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412C0440
void bgs::protocol::BGSMethodOptions::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.BGSMethodOptions)
  // optional uint32 id = 1;
  if (has_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(1, this->id(), output);
  }

  // optional .bgs.protocol.ClientIdentityRoutingType client_identity_routing = 2;
  if (has_client_identity_routing()) {
    ::google::protobuf::internal::WireFormatLite::WriteEnum(
      2, this->client_identity_routing(), output);
  }

  // optional bool enable_fanout = 3;
  if (has_enable_fanout()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(3, this->enable_fanout(), output);
  }

  // optional string legacy_fanout_replacement = 4;
  if (has_legacy_fanout_replacement()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      4, this->legacy_fanout_replacement(), output);
  }

  // optional string forward_key = 5;
  if (has_forward_key()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      5, this->forward_key(), output);
  }

  // optional bool idempotent = 6;
  if (has_idempotent()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(6, this->idempotent(), output);
  }

  // optional bool handle_destination_unreachable = 7;
  if (has_handle_destination_unreachable()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(7, this->handle_destination_unreachable(), output);
  }

  // optional string custom_region_resolver = 8;
  if (has_custom_region_resolver()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      8, this->custom_region_resolver(), output);
  }

  // optional bool explicit_region_routing = 9;
  if (has_explicit_region_routing()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(9, this->explicit_region_routing(), output);
  }

  // optional bool obsolete = 10;
  if (has_obsolete()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(10, this->obsolete(), output);
  }

  // optional .bgs.protocol.ClientRegisterMethodType client_register_type = 11;
  if (has_client_register_type()) {
    ::google::protobuf::internal::WireFormatLite::WriteEnum(
      11, this->client_register_type(), output);
  }

  // optional string forward_key_proto_file = 12;
  if (has_forward_key_proto_file()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      12, this->forward_key_proto_file(), output);
  }

  // optional string forward_shard_name = 13;
  if (has_forward_shard_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      13, this->forward_shard_name(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.BGSMethodOptions)
}
