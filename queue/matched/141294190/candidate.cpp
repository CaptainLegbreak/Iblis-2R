// bgs::protocol::EntityIdRestriction::SerializeWithCachedSizes, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141294190
void bgs::protocol::EntityIdRestriction::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.EntityIdRestriction)
  // optional bool needed = 1;
  if (has_needed()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(1, this->needed(), output);
  }

  // optional .bgs.protocol.EntityIdRestriction.Kind kind = 2;
  if (has_kind()) {
    ::google::protobuf::internal::WireFormatLite::WriteEnum(
      2, this->kind(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.EntityIdRestriction)
}
