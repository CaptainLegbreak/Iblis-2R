// bgs::protocol::BGSServiceOptions::SerializeWithCachedSizes, as protoc wrote it in service_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/service_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412BE350
void bgs::protocol::BGSServiceOptions::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.BGSServiceOptions)
  // optional string descriptor_name = 1;
  if (has_descriptor_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->descriptor_name(), output);
  }

  // optional uint32 version = 4;
  if (has_version()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(4, this->version(), output);
  }

  // optional string shard_name = 5;
  if (has_shard_name()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      5, this->shard_name(), output);
  }

  // optional bool resolve_client_instance = 6;
  if (has_resolve_client_instance()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(6, this->resolve_client_instance(), output);
  }

  // optional .bgs.protocol.BGSServiceOptions.ServiceType type = 7;
  if (has_type()) {
    ::google::protobuf::internal::WireFormatLite::WriteEnum(
      7, this->type(), output);
  }

  // optional string api_type = 8;
  if (has_api_type()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      8, this->api_type(), output);
  }

  // optional bool is_global = 9;
  if (has_is_global()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(9, this->is_global(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.BGSServiceOptions)
}
