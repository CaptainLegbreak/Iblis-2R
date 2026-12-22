// bgs::protocol::notification::v1::Notification::SerializeWithCachedSizes, as protoc wrote it in notification_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412553F0
void bgs::protocol::notification::v1::Notification::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.notification.v1.Notification)
  // optional .bgs.protocol.EntityId sender_id = 1;
  if (has_sender_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->sender_id(), output);
  }

  // required .bgs.protocol.EntityId target_id = 2;
  if (has_target_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->target_id(), output);
  }

  // required string type = 3;
  if (has_type()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->type(), output);
  }

  // repeated .bgs.protocol.Attribute attribute = 4;
  for (int i = 0; i < this->attribute_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->attribute(i), output);
  }

  // optional .bgs.protocol.EntityId sender_account_id = 5;
  if (has_sender_account_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      5, this->sender_account_id(), output);
  }

  // optional .bgs.protocol.EntityId target_account_id = 6;
  if (has_target_account_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      6, this->target_account_id(), output);
  }

  // optional string sender_battle_tag = 7;
  if (has_sender_battle_tag()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      7, this->sender_battle_tag(), output);
  }

  // optional string target_battle_tag = 8;
  if (has_target_battle_tag()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      8, this->target_battle_tag(), output);
  }

  // optional .bgs.protocol.account.v1.Identity forwarding_identity = 10;
  if (has_forwarding_identity()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      10, this->forwarding_identity(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.notification.v1.Notification)
}
