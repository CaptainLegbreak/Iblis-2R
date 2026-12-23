// bgs::protocol::session::v1::SessionState::SerializeWithCachedSizesToArray, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_Bool
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::GameAccountHandle>(int field_number_arg, const ::bgs::protocol::account::v1::GameAccountHandle& value, uint8* target);   // 0x000000014118E0E0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::GameSessionLocation>(int field_number_arg, const ::bgs::protocol::account::v1::GameSessionLocation& value, uint8* target);   // 0x00000001411900E0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::IgrId>(int field_number_arg, const ::bgs::protocol::account::v1::IgrId& value, uint8* target);   // 0x00000001411901C0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001412A1C20
::google::protobuf::uint8* bgs::protocol::session::v1::SessionState::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.session.v1.SessionState)
  // optional .bgs.protocol.account.v1.GameAccountHandle handle = 1;
  if (has_handle()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->handle(), target);
  }

  // optional string client_address = 2;
  if (has_client_address()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        2, this->client_address(), target);
  }

  // optional uint64 last_tick_time = 3;
  if (has_last_tick_time()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(3, this->last_tick_time(), target);
  }

  // optional uint64 create_time = 4;
  if (has_create_time()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(4, this->create_time(), target);
  }

  // optional bool parental_controls_active = 5;
  if (has_parental_controls_active()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(5, this->parental_controls_active(), target);
  }

  // optional .bgs.protocol.account.v1.GameSessionLocation location = 6;
  if (has_location()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        6, this->location(), target);
  }

  // optional bool using_igr_address = 7;
  if (has_using_igr_address()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(7, this->using_igr_address(), target);
  }

  // optional bool has_benefactor = 8;
  if (has_has_benefactor()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(8, this->has_benefactor(), target);
  }

  // optional .bgs.protocol.account.v1.IgrId igr_id = 9;
  if (has_igr_id()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        9, this->igr_id(), target);
  }

  // optional bool deductible = 10;
  if (has_deductible()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(10, this->deductible(), target);
  }

  // optional uint64 expire_time_ms = 11;
  if (has_expire_time_ms()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(11, this->expire_time_ms(), target);
  }

  // optional string mac_address = 12;
  if (has_mac_address()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        12, this->mac_address(), target);
  }

  // optional bool igr_paid = 13;
  if (has_igr_paid()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(13, this->igr_paid(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.session.v1.SessionState)
  return target;
}
