// bgs::protocol::session::v2::client::SessionState::SerializeWithCachedSizes, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412803D0
void bgs::protocol::session::v2::client::SessionState::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.session.v2.client.SessionState)
  // optional .bgs.protocol.session.v2.client.SessionId session_id = 1;
  if (has_session_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->session_id(), output);
  }

  // optional uint64 create_time_ms = 2;
  if (has_create_time_ms()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(2, this->create_time_ms(), output);
  }

  // optional .bgs.protocol.session.v2.client.BillingState billing = 3;
  if (has_billing()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->billing(), output);
  }

  // optional .bgs.protocol.session.v2.client.SessionConstraint constraint = 4;
  if (has_constraint()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->constraint(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.session.v2.client.SessionState)
}
