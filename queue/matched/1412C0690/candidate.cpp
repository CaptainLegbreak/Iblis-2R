// bgs::protocol::BGSMethodOptions::SerializeWithCachedSizesToArray, as protoc wrote it in method_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt32
#define IBLIS_KEPT_Bool
#define IBLIS_KEPT_String
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/global_extensions/method_options.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/global_extensions/method_options.ltcg.h"

// 0x00000001412C0690
::google::protobuf::uint8* bgs::protocol::BGSMethodOptions::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.BGSMethodOptions)
  // optional uint32 id = 1;
  if (has_id()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(1, this->id(), target);
  }

  // optional .bgs.protocol.ClientIdentityRoutingType client_identity_routing = 2;
  if (has_client_identity_routing()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteEnumToArray(
      2, this->client_identity_routing(), target);
  }

  // optional bool enable_fanout = 3;
  if (has_enable_fanout()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(3, this->enable_fanout(), target);
  }

  // optional string legacy_fanout_replacement = 4;
  if (has_legacy_fanout_replacement()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        4, this->legacy_fanout_replacement(), target);
  }

  // optional string forward_key = 5;
  if (has_forward_key()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        5, this->forward_key(), target);
  }

  // optional bool idempotent = 6;
  if (has_idempotent()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(6, this->idempotent(), target);
  }

  // optional bool handle_destination_unreachable = 7;
  if (has_handle_destination_unreachable()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(7, this->handle_destination_unreachable(), target);
  }

  // optional string custom_region_resolver = 8;
  if (has_custom_region_resolver()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        8, this->custom_region_resolver(), target);
  }

  // optional bool explicit_region_routing = 9;
  if (has_explicit_region_routing()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(9, this->explicit_region_routing(), target);
  }

  // optional bool obsolete = 10;
  if (has_obsolete()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(10, this->obsolete(), target);
  }

  // optional .bgs.protocol.ClientRegisterMethodType client_register_type = 11;
  if (has_client_register_type()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteEnumToArray(
      11, this->client_register_type(), target);
  }

  // optional string forward_key_proto_file = 12;
  if (has_forward_key_proto_file()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        12, this->forward_key_proto_file(), target);
  }

  // optional string forward_shard_name = 13;
  if (has_forward_shard_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        13, this->forward_shard_name(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.BGSMethodOptions)
  return target;
}
