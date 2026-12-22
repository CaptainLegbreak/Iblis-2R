// bgs::protocol::session::v2::client::BenefactorState::SerializeWithCachedSizes, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412817C0
void bgs::protocol::session::v2::client::BenefactorState::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.session.v2.client.BenefactorState)
  // optional .bgs.protocol.session.v2.client.BenefactorId benefactor_id = 1;
  if (has_benefactor_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->benefactor_id(), output);
  }

  // optional bool registered_location = 2;
  if (has_registered_location()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(2, this->registered_location(), output);
  }

  // optional bool activated = 3;
  if (has_activated()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(3, this->activated(), output);
  }

  // optional bool igr_paid = 4;
  if (has_igr_paid()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(4, this->igr_paid(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.session.v2.client.BenefactorState)
}
