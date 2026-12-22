// bgs::protocol::session::v1::GetSessionStateByBenefactorResponse::SerializeWithCachedSizes, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411BAFE0
void bgs::protocol::session::v1::GetSessionStateByBenefactorResponse::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.session.v1.GetSessionStateByBenefactorResponse)
  // optional .bgs.protocol.account.v1.GameAccountHandle benefactor_handle = 1 [deprecated = true];
  if (has_benefactor_handle()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->benefactor_handle(), output);
  }

  // repeated .bgs.protocol.session.v1.SessionState session = 2;
  for (int i = 0; i < this->session_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->session(i), output);
  }

  // optional uint32 minutes_remaining = 3;
  if (has_minutes_remaining()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(3, this->minutes_remaining(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.session.v1.GetSessionStateByBenefactorResponse)
}
