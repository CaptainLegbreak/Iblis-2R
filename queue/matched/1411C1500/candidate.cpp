// bgs::protocol::session::v1::SessionQueueUpdatedNotification::SerializeWithCachedSizes, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411C1500
void bgs::protocol::session::v1::SessionQueueUpdatedNotification::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.session.v1.SessionQueueUpdatedNotification)
  // optional .bgs.protocol.account.v1.Identity identity = 1;
  if (has_identity()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->identity(), output);
  }

  // optional string session_id = 2;
  if (has_session_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->session_id(), output);
  }

  // optional uint32 position = 3;
  if (has_position()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(3, this->position(), output);
  }

  // optional uint64 avg_creation_time_ms = 4;
  if (has_avg_creation_time_ms()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(4, this->avg_creation_time_ms(), output);
  }

  // optional uint64 queued_time_ms = 5;
  if (has_queued_time_ms()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(5, this->queued_time_ms(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.session.v1.SessionQueueUpdatedNotification)
}
