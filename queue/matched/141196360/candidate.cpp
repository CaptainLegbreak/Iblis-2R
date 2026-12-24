// WireFormatLite::WriteMessageNoVirtualToArray<bgs::protocol::presence::v1::FieldKey>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt32
#define IBLIS_KEPT_UInt64
#include "bgs/low/pb/client/presence_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline ::google::protobuf::uint8* bgs::protocol::presence::v1::FieldKey::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.presence.v1.FieldKey)
  // required uint32 program = 1;
  if (has_program()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(1, this->program(), target);
  }

  // required uint32 group = 2;
  if (has_group()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(2, this->group(), target);
  }

  // required uint32 field = 3;
  if (has_field()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(3, this->field(), target);
  }

  // optional uint64 unique_id = 4;
  if (has_unique_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(4, this->unique_id(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.presence.v1.FieldKey)
  return target;
}

namespace google {
namespace protobuf {
namespace internal {

// 0x0000000141196360
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::presence::v1::FieldKey>(
    int field_number, const ::bgs::protocol::presence::v1::FieldKey& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::bgs::protocol::presence::v1::FieldKey::GetCachedSize(), target);
  return value.::bgs::protocol::presence::v1::FieldKey
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
