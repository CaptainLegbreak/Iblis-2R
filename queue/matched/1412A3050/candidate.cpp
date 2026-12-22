// bgs::protocol::session::v1::GameSessionInfo::SerializeWithCachedSizes, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412A3050
void bgs::protocol::session::v1::GameSessionInfo::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.session.v1.GameSessionInfo)
  // optional uint32 start_time = 3 [deprecated = true];
  if (has_start_time()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(3, this->start_time(), output);
  }

  // optional .bgs.protocol.session.v1.GameSessionLocation location = 4;
  if (has_location()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->location(), output);
  }

  // optional bool has_benefactor = 5;
  if (has_has_benefactor()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(5, this->has_benefactor(), output);
  }

  // optional bool is_using_igr = 6;
  if (has_is_using_igr()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(6, this->is_using_igr(), output);
  }

  // optional bool parental_controls_active = 7;
  if (has_parental_controls_active()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(7, this->parental_controls_active(), output);
  }

  // optional uint64 start_time_sec = 8;
  if (has_start_time_sec()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(8, this->start_time_sec(), output);
  }

  // optional .bgs.protocol.session.v1.IgrId igr_id = 9;
  if (has_igr_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      9, this->igr_id(), output);
  }

  // optional fixed32 platform_id = 10;
  if (has_platform_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(10, this->platform_id(), output);
  }

  // optional bool igr_paid = 11;
  if (has_igr_paid()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(11, this->igr_paid(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.session.v1.GameSessionInfo)
}
