// WireFormatLite::WriteMessageNoVirtualToArray<bgs::protocol::account::v1::GameStatus>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Bool
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_Fixed32
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/account_types.ltcg.h"

__forceinline ::google::protobuf::uint8* bgs::protocol::account::v1::GameStatus::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.account.v1.GameStatus)
  // optional bool is_suspended = 4;
  if (has_is_suspended()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(4, this->is_suspended(), target);
  }

  // optional bool is_banned = 5;
  if (has_is_banned()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(5, this->is_banned(), target);
  }

  // optional uint64 suspension_expires = 6;
  if (has_suspension_expires()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(6, this->suspension_expires(), target);
  }

  // optional fixed32 program = 7;
  if (has_program()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteFixed32ToArray(7, this->program(), target);
  }

  // optional bool is_locked = 8;
  if (has_is_locked()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(8, this->is_locked(), target);
  }

  // optional bool is_bam_unlockable = 9;
  if (has_is_bam_unlockable()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(9, this->is_bam_unlockable(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.account.v1.GameStatus)
  return target;
}

namespace google {
namespace protobuf {
namespace internal {

// 0x000000014110C7B0
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::GameStatus>(
    int field_number, const ::bgs::protocol::account::v1::GameStatus& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::bgs::protocol::account::v1::GameStatus::GetCachedSize(), target);
  return value.::bgs::protocol::account::v1::GameStatus
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
