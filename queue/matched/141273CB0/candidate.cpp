// bgs::protocol::connection::v1::ClientSdkVersionInfo::SerializeWithCachedSizesToArray, as protoc wrote it in connection_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::SemanticVersion>(int field_number_arg, const ::bgs::protocol::SemanticVersion& value, uint8* target);   // 0x00000001412796D0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x0000000141273CB0
::google::protobuf::uint8* bgs::protocol::connection::v1::ClientSdkVersionInfo::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.connection.v1.ClientSdkVersionInfo)
  // optional string sdk_name = 1;
  if (has_sdk_name()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        1, this->sdk_name(), target);
  }

  // optional .bgs.protocol.SemanticVersion sdk_version = 2;
  if (has_sdk_version()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->sdk_version(), target);
  }

  // optional .bgs.protocol.SemanticVersion protocol_version = 3;
  if (has_protocol_version()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        3, this->protocol_version(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.connection.v1.ClientSdkVersionInfo)
  return target;
}
