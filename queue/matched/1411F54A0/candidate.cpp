// WireFormatLite::WriteMessageNoVirtualToArray<bgs::protocol::connection::v1::ConnectionMeteringContentHandles>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/connection_service.ltcg.h"

__forceinline ::google::protobuf::uint8* bgs::protocol::connection::v1::ConnectionMeteringContentHandles::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.connection.v1.ConnectionMeteringContentHandles)
  // repeated .bgs.protocol.ContentHandle content_handle = 1;
  for (int i = 0; i < this->content_handle_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->content_handle(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.connection.v1.ConnectionMeteringContentHandles)
  return target;
}

namespace google {
namespace protobuf {
namespace internal {

// 0x00000001411F54A0
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::connection::v1::ConnectionMeteringContentHandles>(
    int field_number, const ::bgs::protocol::connection::v1::ConnectionMeteringContentHandles& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::bgs::protocol::connection::v1::ConnectionMeteringContentHandles::GetCachedSize(), target);
  return value.::bgs::protocol::connection::v1::ConnectionMeteringContentHandles
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
