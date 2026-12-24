// WireFormatLite::WriteMessageNoVirtualToArray<bgs::protocol::notification::v2::client::UserDescription>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt64
#include "bgs/low/pb/client/api/client/v2/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline ::google::protobuf::uint8* bgs::protocol::notification::v2::client::UserDescription::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.notification.v2.client.UserDescription)
  // optional uint64 account_id = 1;
  if (has_account_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(1, this->account_id(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.notification.v2.client.UserDescription)
  return target;
}

namespace google {
namespace protobuf {
namespace internal {

// 0x00000001411CAA20
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::notification::v2::client::UserDescription>(
    int field_number, const ::bgs::protocol::notification::v2::client::UserDescription& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::bgs::protocol::notification::v2::client::UserDescription::GetCachedSize(), target);
  return value.::bgs::protocol::notification::v2::client::UserDescription
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
