// bgs::protocol::presence::v1::StateChangedNotification::SerializeWithCachedSizesToArray, as protoc wrote it in presence_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/presence_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::AccountId>(int field_number_arg, const ::bgs::protocol::account::v1::AccountId& value, uint8* target);   // 0x000000014118E480
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::presence::v1::PresenceState>(int field_number_arg, const ::bgs::protocol::presence::v1::PresenceState& value, uint8* target);   // 0x00000001412AF580

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001412AEFB0
::google::protobuf::uint8* bgs::protocol::presence::v1::StateChangedNotification::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.presence.v1.StateChangedNotification)
  // optional .bgs.protocol.account.v1.AccountId subscriber_id = 1;
  if (has_subscriber_id()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->subscriber_id(), target);
  }

  // repeated .bgs.protocol.presence.v1.PresenceState state = 2;
  for (int i = 0; i < this->state_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->state(i), target);
  }

  // optional uint32 subscriber_program = 3;
  if (has_subscriber_program()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(3, this->subscriber_program(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.presence.v1.StateChangedNotification)
  return target;
}
