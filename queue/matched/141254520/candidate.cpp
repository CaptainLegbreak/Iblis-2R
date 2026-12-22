// bgs::protocol::notification::v1::Subscription::SerializeWithCachedSizes, as protoc wrote it in notification_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141254520
void bgs::protocol::notification::v1::Subscription::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.notification.v1.Subscription)
  // repeated .bgs.protocol.notification.v1.Target target = 1;
  for (int i = 0; i < this->target_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->target(i), output);
  }

  // optional .bgs.protocol.account.v1.Identity subscriber = 2;
  if (has_subscriber()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->subscriber(), output);
  }

  // optional bool delivery_required = 3 [deprecated = true];
  if (has_delivery_required()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(3, this->delivery_required(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.notification.v1.Subscription)
}
