// bgs::protocol::RepeatedFieldRestriction::SerializeWithCachedSizes, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141291790
void bgs::protocol::RepeatedFieldRestriction::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.RepeatedFieldRestriction)
  // optional .bgs.protocol.UnsignedIntRange size = 1;
  if (has_size()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->size(), output);
  }

  // optional bool unique = 2;
  if (has_unique()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(2, this->unique(), output);
  }

  // optional .bgs.protocol.SignedFieldRestriction signed = 3;
  if (has_signed_()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->signed_(), output);
  }

  // optional .bgs.protocol.UnsignedFieldRestriction unsigned = 4;
  if (has_unsigned_()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->unsigned_(), output);
  }

  // optional .bgs.protocol.FloatFieldRestriction float = 5;
  if (has_float_()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      5, this->float_(), output);
  }

  // optional .bgs.protocol.StringFieldRestriction string = 6;
  if (has_string()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      6, this->string(), output);
  }

  // optional .bgs.protocol.EntityIdRestriction entity_id = 7;
  if (has_entity_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      7, this->entity_id(), output);
  }

  // optional .bgs.protocol.StringFieldRestriction bytes = 8;
  if (has_bytes()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      8, this->bytes(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.RepeatedFieldRestriction)
}
