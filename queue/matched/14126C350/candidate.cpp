// bgs::protocol::ErrorInfo::SerializeWithCachedSizesToArray, as protoc wrote it in rpc_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_UInt32
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/rpc_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::ProcessId>(int field_number_arg, const ::bgs::protocol::ProcessId& value, uint8* target);   // 0x00000001411AC7D0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// rpc_types.pb.cc, inlined here by link-time code generation
__forceinline ::google::protobuf::uint8* bgs::protocol::ObjectAddress::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.ObjectAddress)
  // required .bgs.protocol.ProcessId host = 1;
  if (has_host()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->host(), target);
  }

  // optional uint64 object_id = 2 [default = 0];
  if (has_object_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(2, this->object_id(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.ObjectAddress)
  return target;
}

// 0x000000014126C350
::google::protobuf::uint8* bgs::protocol::ErrorInfo::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.ErrorInfo)
  // required .bgs.protocol.ObjectAddress object_address = 1;
  if (has_object_address()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->object_address(), target);
  }

  // required uint32 status = 2;
  if (has_status()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(2, this->status(), target);
  }

  // required uint32 service_hash = 3;
  if (has_service_hash()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(3, this->service_hash(), target);
  }

  // required uint32 method_id = 4;
  if (has_method_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(4, this->method_id(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.ErrorInfo)
  return target;
}
