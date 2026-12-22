// bgs::protocol::authentication::v2::client::LogonQueueUpdateNotification::SerializeWithCachedSizes, as protoc wrote it in authentication_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/authentication_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014128C200
void bgs::protocol::authentication::v2::client::LogonQueueUpdateNotification::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.authentication.v2.client.LogonQueueUpdateNotification)
  // optional .bgs.protocol.authentication.v2.client.LogonQueueState state = 1;
  if (has_state()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->state(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.authentication.v2.client.LogonQueueUpdateNotification)
}
