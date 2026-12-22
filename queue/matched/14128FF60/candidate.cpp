// bgs::protocol::BGSFieldOptions::SerializeWithCachedSizes, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014128FF60
void bgs::protocol::BGSFieldOptions::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.BGSFieldOptions)
  // optional .bgs.protocol.LogOption log = 1;
  if (has_log()) {
    ::google::protobuf::internal::WireFormatLite::WriteEnum(
      1, this->log(), output);
  }

  // optional bool shard_key = 2;
  if (has_shard_key()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(2, this->shard_key(), output);
  }

  // optional bool fanout_key = 3;
  if (has_fanout_key()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(3, this->fanout_key(), output);
  }

  // optional bool client_instance_key = 4;
  if (has_client_instance_key()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(4, this->client_instance_key(), output);
  }

  // optional string realized_enum = 5;
  if (has_realized_enum()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      5, this->realized_enum(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.BGSFieldOptions)
}
