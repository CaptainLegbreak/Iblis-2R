// WireFormatLite::WriteMessageNoVirtualToArray<bgs::protocol::account::v1::GameAccountFieldOptions>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Bool
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline ::google::protobuf::uint8* bgs::protocol::account::v1::GameAccountFieldOptions::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.account.v1.GameAccountFieldOptions)
  // optional bool all_fields = 1;
  if (has_all_fields()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(1, this->all_fields(), target);
  }

  // optional bool field_game_level_info = 2;
  if (has_field_game_level_info()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(2, this->field_game_level_info(), target);
  }

  // optional bool field_game_time_info = 3;
  if (has_field_game_time_info()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(3, this->field_game_time_info(), target);
  }

  // optional bool field_game_status = 4;
  if (has_field_game_status()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(4, this->field_game_status(), target);
  }

  // optional bool field_raf_info = 5;
  if (has_field_raf_info()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(5, this->field_raf_info(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.account.v1.GameAccountFieldOptions)
  return target;
}

namespace google {
namespace protobuf {
namespace internal {

// 0x000000014110AAE0
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::GameAccountFieldOptions>(
    int field_number, const ::bgs::protocol::account::v1::GameAccountFieldOptions& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::bgs::protocol::account::v1::GameAccountFieldOptions::GetCachedSize(), target);
  return value.::bgs::protocol::account::v1::GameAccountFieldOptions
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
