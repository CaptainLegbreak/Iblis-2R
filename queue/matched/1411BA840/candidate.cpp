// bgs::protocol::session::v1::GetSessionStateByBenefactorRequest::SerializeWithCachedSizes, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411BA840
void bgs::protocol::session::v1::GetSessionStateByBenefactorRequest::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.session.v1.GetSessionStateByBenefactorRequest)
  // optional .bgs.protocol.account.v1.GameAccountHandle benefactor_handle = 1 [deprecated = true];
  if (has_benefactor_handle()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->benefactor_handle(), output);
  }

  // optional bool include_billing_disabled = 2 [default = false];
  if (has_include_billing_disabled()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(2, this->include_billing_disabled(), output);
  }

  // optional string benefactor_uuid = 3;
  if (has_benefactor_uuid()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->benefactor_uuid(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.session.v1.GetSessionStateByBenefactorRequest)
}
