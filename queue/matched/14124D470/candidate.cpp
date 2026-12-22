// bgs::protocol::notification::v2::client::Filter::SerializeWithCachedSizes, as protoc wrote it in notification_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014124D470
void bgs::protocol::notification::v2::client::Filter::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.notification.v2.client.Filter)
  // optional uint32 title_id = 1;
  if (has_title_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(1, this->title_id(), output);
  }

  // optional .bgs.protocol.account.v1.GameAccountHandle handle = 2;
  if (has_handle()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->handle(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.notification.v2.client.Filter)
}
