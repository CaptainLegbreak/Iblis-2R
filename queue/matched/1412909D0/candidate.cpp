// bgs::protocol::FieldRestriction::SerializeWithCachedSizes, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412909D0
void bgs::protocol::FieldRestriction::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.FieldRestriction)
  // optional .bgs.protocol.SignedFieldRestriction signed = 1;
  if (has_signed_()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->signed_(), output);
  }

  // optional .bgs.protocol.UnsignedFieldRestriction unsigned = 2;
  if (has_unsigned_()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->unsigned_(), output);
  }

  // optional .bgs.protocol.FloatFieldRestriction float = 3;
  if (has_float_()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->float_(), output);
  }

  // optional .bgs.protocol.StringFieldRestriction string = 4;
  if (has_string()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->string(), output);
  }

  // optional .bgs.protocol.RepeatedFieldRestriction repeated = 5;
  if (has_repeated()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      5, this->repeated(), output);
  }

  // optional .bgs.protocol.MessageFieldRestriction message = 6;
  if (has_message()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      6, this->message(), output);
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
  // @@protoc_insertion_point(serialize_end:bgs.protocol.FieldRestriction)
}
