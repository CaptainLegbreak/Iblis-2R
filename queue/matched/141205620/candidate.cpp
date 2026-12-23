// bgs::protocol::whisper::v1::SendOptions::SerializeWithCachedSizesToArray, as protoc wrote it in whisper_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/whisper_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::AccountId>(int field_number_arg, const ::bgs::protocol::account::v1::AccountId& value, uint8* target);   // 0x000000014118E480

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x0000000141205620
::google::protobuf::uint8* bgs::protocol::whisper::v1::SendOptions::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.whisper.v1.SendOptions)
  // optional .bgs.protocol.account.v1.AccountId target_id = 1;
  if (has_target_id()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->target_id(), target);
  }

  // optional string content = 2;
  if (has_content()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        2, this->content(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.whisper.v1.SendOptions)
  return target;
}
