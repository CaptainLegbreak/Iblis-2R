// bgs::protocol::connection::v1::ConnectRequest::SerializeWithCachedSizesToArray, as protoc wrote it in connection_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Bool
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
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::ProcessId>(int field_number_arg, const ::bgs::protocol::ProcessId& value, uint8* target);   // 0x00000001411AC7D0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::SemanticVersion>(int field_number_arg, const ::bgs::protocol::SemanticVersion& value, uint8* target);   // 0x00000001412796D0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// connection_service.pb.cc, inlined here by link-time code generation
__forceinline ::google::protobuf::uint8* bgs::protocol::connection::v1::ClientSdkVersionInfo::SerializeWithCachedSizesToArray(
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

// 0x0000000141274910
::google::protobuf::uint8* bgs::protocol::connection::v1::ConnectRequest::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.connection.v1.ConnectRequest)
  // optional .bgs.protocol.ProcessId client_id = 1;
  if (has_client_id()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->client_id(), target);
  }

  // optional .bgs.protocol.connection.v1.BindRequest bind_request = 2;
  if (has_bind_request()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->bind_request(), target);
  }

  // optional bool use_bindless_rpc = 3 [default = true];
  if (has_use_bindless_rpc()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(3, this->use_bindless_rpc(), target);
  }

  // optional .bgs.protocol.connection.v1.MeteringLevel metering_level = 4;
  if (has_metering_level()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteEnumToArray(
      4, this->metering_level(), target);
  }

  // optional .bgs.protocol.connection.v1.ClientSdkVersionInfo client_sdk_info = 5;
  if (has_client_sdk_info()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        5, this->client_sdk_info(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.connection.v1.ConnectRequest)
  return target;
}
