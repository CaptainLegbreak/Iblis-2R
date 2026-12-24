// WireFormatLite::WriteMessageNoVirtualToArray<bgs::protocol::session::v1::SessionOptions>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Bool
#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline ::google::protobuf::uint8* bgs::protocol::session::v1::SessionOptions::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.session.v1.SessionOptions)
  // optional bool billing = 1 [default = true];
  if (has_billing()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(1, this->billing(), target);
  }

  // optional bool presence = 2 [default = true];
  if (has_presence()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(2, this->presence(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.session.v1.SessionOptions)
  return target;
}

namespace google {
namespace protobuf {
namespace internal {

// 0x0000000141129A50
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::session::v1::SessionOptions>(
    int field_number, const ::bgs::protocol::session::v1::SessionOptions& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::bgs::protocol::session::v1::SessionOptions::GetCachedSize(), target);
  return value.::bgs::protocol::session::v1::SessionOptions
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
