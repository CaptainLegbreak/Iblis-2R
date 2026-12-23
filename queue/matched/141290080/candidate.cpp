// bgs::protocol::BGSFieldOptions::SerializeWithCachedSizesToArray, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Bool
#define IBLIS_KEPT_String
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/global_extensions/field_options.ltcg.h"

// 0x0000000141290080
::google::protobuf::uint8* bgs::protocol::BGSFieldOptions::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.BGSFieldOptions)
  // optional .bgs.protocol.LogOption log = 1;
  if (has_log()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteEnumToArray(
      1, this->log(), target);
  }

  // optional bool shard_key = 2;
  if (has_shard_key()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(2, this->shard_key(), target);
  }

  // optional bool fanout_key = 3;
  if (has_fanout_key()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(3, this->fanout_key(), target);
  }

  // optional bool client_instance_key = 4;
  if (has_client_instance_key()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(4, this->client_instance_key(), target);
  }

  // optional string realized_enum = 5;
  if (has_realized_enum()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        5, this->realized_enum(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.BGSFieldOptions)
  return target;
}
