// bgs::protocol::BGSServiceOptions::SerializeWithCachedSizesToArray, as protoc wrote it in service_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_KEPT_UInt32
#define IBLIS_KEPT_Bool
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/global_extensions/service_options.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/global_extensions/service_options.ltcg.h"

// 0x00000001412BE4B0
::google::protobuf::uint8* bgs::protocol::BGSServiceOptions::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.BGSServiceOptions)
  // optional string descriptor_name = 1;
  if (has_descriptor_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        1, this->descriptor_name(), target);
  }

  // optional uint32 version = 4;
  if (has_version()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(4, this->version(), target);
  }

  // optional string shard_name = 5;
  if (has_shard_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        5, this->shard_name(), target);
  }

  // optional bool resolve_client_instance = 6;
  if (has_resolve_client_instance()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(6, this->resolve_client_instance(), target);
  }

  // optional .bgs.protocol.BGSServiceOptions.ServiceType type = 7;
  if (has_type()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteEnumToArray(
      7, this->type(), target);
  }

  // optional string api_type = 8;
  if (has_api_type()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        8, this->api_type(), target);
  }

  // optional bool is_global = 9;
  if (has_is_global()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(9, this->is_global(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.BGSServiceOptions)
  return target;
}
