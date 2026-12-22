// bgs::protocol::Variant::SerializeWithCachedSizes, as protoc wrote it in attribute_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/attribute_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141198000
void bgs::protocol::Variant::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.Variant)
  // optional bool bool_value = 2;
  if (has_bool_value()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(2, this->bool_value(), output);
  }

  // optional int64 int_value = 3;
  if (has_int_value()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt64(3, this->int_value(), output);
  }

  // optional double float_value = 4;
  if (has_float_value()) {
    ::google::protobuf::internal::WireFormatLite::WriteDouble(4, this->float_value(), output);
  }

  // optional string string_value = 5;
  if (has_string_value()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      5, this->string_value(), output);
  }

  // optional bytes blob_value = 6;
  if (has_blob_value()) {
    ::google::protobuf::internal::WireFormatLite::WriteBytesMaybeAliased(
      6, this->blob_value(), output);
  }

  // optional bytes message_value = 7;
  if (has_message_value()) {
    ::google::protobuf::internal::WireFormatLite::WriteBytesMaybeAliased(
      7, this->message_value(), output);
  }

  // optional string fourcc_value = 8;
  if (has_fourcc_value()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      8, this->fourcc_value(), output);
  }

  // optional uint64 uint_value = 9;
  if (has_uint_value()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(9, this->uint_value(), output);
  }

  // optional .bgs.protocol.EntityId entity_id_value = 10;
  if (has_entity_id_value()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      10, this->entity_id_value(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.Variant)
}
