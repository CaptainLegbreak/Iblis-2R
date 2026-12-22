// bgs::protocol::whisper::v1::TypingIndicatorNotification::SerializeWithCachedSizesToArray, as protoc wrote it in whisper_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/whisper_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/whisper_listener.ltcg.h"

// 0x0000000141200BE0
::google::protobuf::uint8* bgs::protocol::whisper::v1::TypingIndicatorNotification::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.whisper.v1.TypingIndicatorNotification)
  // optional .bgs.protocol.account.v1.AccountId subscriber_id = 1;
  if (has_subscriber_id()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->subscriber_id(), target);
  }

  // optional .bgs.protocol.account.v1.AccountId sender_id = 2;
  if (has_sender_id()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->sender_id(), target);
  }

  // optional .bgs.protocol.TypingIndicator action = 3;
  if (has_action()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteEnumToArray(
      3, this->action(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.whisper.v1.TypingIndicatorNotification)
  return target;
}
