// bgs::protocol::FieldRestriction::SerializeWithCachedSizesToArray, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Bool
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::SignedFieldRestriction>(int field_number_arg, const ::bgs::protocol::SignedFieldRestriction& value, uint8* target);   // 0x0000000141295380
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::UnsignedFieldRestriction>(int field_number_arg, const ::bgs::protocol::UnsignedFieldRestriction& value, uint8* target);   // 0x00000001412954F0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::FloatFieldRestriction>(int field_number_arg, const ::bgs::protocol::FloatFieldRestriction& value, uint8* target);   // 0x0000000141295600
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::StringFieldRestriction>(int field_number_arg, const ::bgs::protocol::StringFieldRestriction& value, uint8* target);   // 0x0000000141295680
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::EntityIdRestriction>(int field_number_arg, const ::bgs::protocol::EntityIdRestriction& value, uint8* target);   // 0x0000000141295780

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// field_options.pb.cc, inlined here by link-time code generation
__forceinline ::google::protobuf::uint8* bgs::protocol::MessageFieldRestriction::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.MessageFieldRestriction)
  // optional bool needed = 1;
  if (has_needed()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(1, this->needed(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.MessageFieldRestriction)
  return target;
}

// 0x0000000141290D90
::google::protobuf::uint8* bgs::protocol::FieldRestriction::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.FieldRestriction)
  // optional .bgs.protocol.SignedFieldRestriction signed = 1;
  if (has_signed_()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->signed_(), target);
  }

  // optional .bgs.protocol.UnsignedFieldRestriction unsigned = 2;
  if (has_unsigned_()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->unsigned_(), target);
  }

  // optional .bgs.protocol.FloatFieldRestriction float = 3;
  if (has_float_()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        3, this->float_(), target);
  }

  // optional .bgs.protocol.StringFieldRestriction string = 4;
  if (has_string()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        4, this->string(), target);
  }

  // optional .bgs.protocol.RepeatedFieldRestriction repeated = 5;
  if (has_repeated()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        5, this->repeated(), target);
  }

  // optional .bgs.protocol.MessageFieldRestriction message = 6;
  if (has_message()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        6, this->message(), target);
  }

  // optional .bgs.protocol.EntityIdRestriction entity_id = 7;
  if (has_entity_id()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        7, this->entity_id(), target);
  }

  // optional .bgs.protocol.StringFieldRestriction bytes = 8;
  if (has_bytes()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        8, this->bytes(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.FieldRestriction)
  return target;
}
