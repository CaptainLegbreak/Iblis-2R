// bgs::protocol::whisper::v1::GetWhisperMessagesRequest::SerializeWithCachedSizesToArray, as protoc wrote it in whisper_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_UInt32
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/whisper_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::AccountId>(int field_number_arg, const ::bgs::protocol::account::v1::AccountId& value, uint8* target);   // 0x000000014118E480

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// event_view_types.pb.cc, inlined here by link-time code generation
__forceinline ::google::protobuf::uint8* bgs::protocol::GetEventOptions::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.GetEventOptions)
  // optional uint64 fetch_from = 1;
  if (has_fetch_from()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(1, this->fetch_from(), target);
  }

  // optional uint64 fetch_until = 2;
  if (has_fetch_until()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(2, this->fetch_until(), target);
  }

  // optional uint32 max_events = 3;
  if (has_max_events()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(3, this->max_events(), target);
  }

  // optional .bgs.protocol.EventOrder order = 4;
  if (has_order()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteEnumToArray(
      4, this->order(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.GetEventOptions)
  return target;
}

// 0x000000014125C660
::google::protobuf::uint8* bgs::protocol::whisper::v1::GetWhisperMessagesRequest::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.whisper.v1.GetWhisperMessagesRequest)
  // optional .bgs.protocol.account.v1.AccountId agent_id = 1;
  if (has_agent_id()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->agent_id(), target);
  }

  // optional .bgs.protocol.account.v1.AccountId target_id = 2;
  if (has_target_id()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->target_id(), target);
  }

  // optional .bgs.protocol.GetEventOptions options = 3;
  if (has_options()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        3, this->options(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.whisper.v1.GetWhisperMessagesRequest)
  return target;
}
