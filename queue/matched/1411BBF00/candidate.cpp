// bgs::protocol::session::v1::GetSessionStateRequest::SerializeWithCachedSizes, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411BBF00
void bgs::protocol::session::v1::GetSessionStateRequest::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.session.v1.GetSessionStateRequest)
  // optional .bgs.protocol.account.v1.GameAccountHandle handle = 1;
  if (has_handle()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->handle(), output);
  }

  // optional bool include_billing_disabled = 2 [default = false];
  if (has_include_billing_disabled()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(2, this->include_billing_disabled(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.session.v1.GetSessionStateRequest)
}
