// bgs::protocol::RepeatedFieldRestriction::SerializeWithCachedSizesToArray, as protoc wrote it in field_options.pb.cc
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
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::UnsignedIntRange>(int field_number_arg, const ::bgs::protocol::UnsignedIntRange& value, uint8* target);   // 0x0000000141295EE0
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

// 0x0000000141291B10
::google::protobuf::uint8* bgs::protocol::RepeatedFieldRestriction::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.RepeatedFieldRestriction)
  // optional .bgs.protocol.UnsignedIntRange size = 1;
  if (has_size()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->size(), target);
  }

  // optional bool unique = 2;
  if (has_unique()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(2, this->unique(), target);
  }

  // optional .bgs.protocol.SignedFieldRestriction signed = 3;
  if (has_signed_()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        3, this->signed_(), target);
  }

  // optional .bgs.protocol.UnsignedFieldRestriction unsigned = 4;
  if (has_unsigned_()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        4, this->unsigned_(), target);
  }

  // optional .bgs.protocol.FloatFieldRestriction float = 5;
  if (has_float_()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        5, this->float_(), target);
  }

  // optional .bgs.protocol.StringFieldRestriction string = 6;
  if (has_string()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        6, this->string(), target);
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
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.RepeatedFieldRestriction)
  return target;
}
