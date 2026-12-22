// bgs::protocol::session::v1::SessionGameTimeWarningNotification::SerializeWithCachedSizes, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411C0AF0
void bgs::protocol::session::v1::SessionGameTimeWarningNotification::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.session.v1.SessionGameTimeWarningNotification)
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

  // optional uint32 remaining_time_duration_min = 3;
  if (has_remaining_time_duration_min()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(3, this->remaining_time_duration_min(), output);
  }

  // optional uint32 restriction_type = 4;
  if (has_restriction_type()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(4, this->restriction_type(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.session.v1.SessionGameTimeWarningNotification)
}
