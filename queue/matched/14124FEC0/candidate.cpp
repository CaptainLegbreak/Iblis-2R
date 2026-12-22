// bgs::protocol::notification::v2::client::SendNotificationRequest::SerializeWithCachedSizes, as protoc wrote it in notification_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/notification_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014124FEC0
void bgs::protocol::notification::v2::client::SendNotificationRequest::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.notification.v2.client.SendNotificationRequest)
  // optional .bgs.protocol.notification.v2.client.SendNotificationOptions options = 2;
  if (has_options()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->options(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.notification.v2.client.SendNotificationRequest)
}
