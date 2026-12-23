// bgs::protocol::Variant::SerializeWithCachedSizesToArray, as protoc wrote it in attribute_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Bool
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_Double
#define IBLIS_KEPT_String
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/attribute_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::EntityId>(int field_number_arg, const ::bgs::protocol::EntityId& value, uint8* target);   // 0x000000014118EFD0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001411981F0
::google::protobuf::uint8* bgs::protocol::Variant::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.Variant)
  // optional bool bool_value = 2;
  if (has_bool_value()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(2, this->bool_value(), target);
  }

  // optional int64 int_value = 3;
  if (has_int_value()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(3, this->int_value(), target);
  }

  // optional double float_value = 4;
  if (has_float_value()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteDoubleToArray(4, this->float_value(), target);
  }

  // optional string string_value = 5;
  if (has_string_value()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        5, this->string_value(), target);
  }

  // optional bytes blob_value = 6;
  if (has_blob_value()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        6, this->blob_value(), target);
  }

  // optional bytes message_value = 7;
  if (has_message_value()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        7, this->message_value(), target);
  }

  // optional string fourcc_value = 8;
  if (has_fourcc_value()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        8, this->fourcc_value(), target);
  }

  // optional uint64 uint_value = 9;
  if (has_uint_value()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(9, this->uint_value(), target);
  }

  // optional .bgs.protocol.EntityId entity_id_value = 10;
  if (has_entity_id_value()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        10, this->entity_id_value(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.Variant)
  return target;
}
