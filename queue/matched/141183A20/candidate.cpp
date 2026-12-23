// bgs::protocol::account::v1::GameSessionInfo::SerializeWithCachedSizesToArray, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt32
#define IBLIS_KEPT_Bool
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_Fixed32
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::GameSessionLocation>(int field_number_arg, const ::bgs::protocol::account::v1::GameSessionLocation& value, uint8* target);   // 0x00000001411900E0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::IgrId>(int field_number_arg, const ::bgs::protocol::account::v1::IgrId& value, uint8* target);   // 0x00000001411901C0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x0000000141183A20
::google::protobuf::uint8* bgs::protocol::account::v1::GameSessionInfo::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.account.v1.GameSessionInfo)
  // optional uint32 start_time = 3 [deprecated = true];
  if (has_start_time()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(3, this->start_time(), target);
  }

  // optional .bgs.protocol.account.v1.GameSessionLocation location = 4;
  if (has_location()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        4, this->location(), target);
  }

  // optional bool has_benefactor = 5;
  if (has_has_benefactor()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(5, this->has_benefactor(), target);
  }

  // optional bool is_using_igr = 6;
  if (has_is_using_igr()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(6, this->is_using_igr(), target);
  }

  // optional bool parental_controls_active = 7;
  if (has_parental_controls_active()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(7, this->parental_controls_active(), target);
  }

  // optional uint64 start_time_sec = 8;
  if (has_start_time_sec()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(8, this->start_time_sec(), target);
  }

  // optional .bgs.protocol.account.v1.IgrId igr_id = 9;
  if (has_igr_id()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        9, this->igr_id(), target);
  }

  // optional fixed32 platform_id = 10;
  if (has_platform_id()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteFixed32ToArray(10, this->platform_id(), target);
  }

  // optional bool igr_paid = 11;
  if (has_igr_paid()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(11, this->igr_paid(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.account.v1.GameSessionInfo)
  return target;
}
