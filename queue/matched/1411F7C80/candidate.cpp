// WireFormatLite::WriteMessageNoVirtualToArray<bgs::protocol::channel::v2::AttributeAssignment>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v2/channel_types.ltcg.h"

__forceinline ::google::protobuf::uint8* bgs::protocol::channel::v2::AttributeAssignment::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.channel.v2.AttributeAssignment)
  // optional .bgs.protocol.account.v1.GameAccountHandle member_id = 1;
  if (has_member_id()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->member_id(), target);
  }

  // repeated .bgs.protocol.v2.Attribute attribute = 2;
  for (int i = 0; i < this->attribute_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->attribute(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.channel.v2.AttributeAssignment)
  return target;
}

namespace google {
namespace protobuf {
namespace internal {

// 0x00000001411F7C80
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::channel::v2::AttributeAssignment>(
    int field_number, const ::bgs::protocol::channel::v2::AttributeAssignment& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::bgs::protocol::channel::v2::AttributeAssignment::GetCachedSize(), target);
  return value.::bgs::protocol::channel::v2::AttributeAssignment
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
