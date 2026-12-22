// bgs::protocol::channel::v2::TypingIndicatorNotification::SerializeWithCachedSizes, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411F4B40
void bgs::protocol::channel::v2::TypingIndicatorNotification::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.channel.v2.TypingIndicatorNotification)
  // optional .bgs.protocol.account.v1.GameAccountHandle agent_id = 1;
  if (has_agent_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->agent_id(), output);
  }

  // optional .bgs.protocol.account.v1.GameAccountHandle subscriber_id = 2;
  if (has_subscriber_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->subscriber_id(), output);
  }

  // optional .bgs.protocol.channel.v2.ChannelId channel_id = 3;
  if (has_channel_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->channel_id(), output);
  }

  // optional .bgs.protocol.account.v1.GameAccountHandle author_id = 4;
  if (has_author_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->author_id(), output);
  }

  // optional uint64 epoch = 5;
  if (has_epoch()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(5, this->epoch(), output);
  }

  // optional .bgs.protocol.TypingIndicator action = 6;
  if (has_action()) {
    ::google::protobuf::internal::WireFormatLite::WriteEnum(
      6, this->action(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.channel.v2.TypingIndicatorNotification)
}
