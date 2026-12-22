// bgs::protocol::presence::v1::FieldKey::SerializeWithCachedSizes, as protoc wrote it in presence_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/presence_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411936B0
void bgs::protocol::presence::v1::FieldKey::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.presence.v1.FieldKey)
  // required uint32 program = 1;
  if (has_program()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(1, this->program(), output);
  }

  // required uint32 group = 2;
  if (has_group()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(2, this->group(), output);
  }

  // required uint32 field = 3;
  if (has_field()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(3, this->field(), output);
  }

  // optional uint64 unique_id = 4;
  if (has_unique_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(4, this->unique_id(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.presence.v1.FieldKey)
}
