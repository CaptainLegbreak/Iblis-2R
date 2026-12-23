// bgs::protocol::authentication::v2::client::LogonRecord::SerializeWithCachedSizesToArray, as protoc wrote it in authentication_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_String
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v2/authentication_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v2::GameAccountHandle>(int field_number_arg, const ::bgs::protocol::account::v2::GameAccountHandle& value, uint8* target);   // 0x0000000141282760

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x000000014128A260
::google::protobuf::uint8* bgs::protocol::authentication::v2::client::LogonRecord::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.authentication.v2.client.LogonRecord)
  // optional uint64 account_id = 1;
  if (has_account_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(1, this->account_id(), target);
  }

  // repeated .bgs.protocol.account.v2.GameAccountHandle game_account = 2;
  for (int i = 0; i < this->game_account_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->game_account(i), target);
  }

  // optional string battle_tag = 3;
  if (has_battle_tag()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        3, this->battle_tag(), target);
  }

  // optional string geoip_country = 4;
  if (has_geoip_country()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        4, this->geoip_country(), target);
  }

  // optional bytes session_key = 5;
  if (has_session_key()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteBytesToArray(
        5, this->session_key(), target);
  }

  // optional bool employee_only_mode = 6;
  if (has_employee_only_mode()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(6, this->employee_only_mode(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.authentication.v2.client.LogonRecord)
  return target;
}
