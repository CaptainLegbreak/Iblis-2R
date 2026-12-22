// bgs::protocol::session::v1::SessionState::SerializeWithCachedSizes, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412A18B0
void bgs::protocol::session::v1::SessionState::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.session.v1.SessionState)
  // optional .bgs.protocol.account.v1.GameAccountHandle handle = 1;
  if (has_handle()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->handle(), output);
  }

  // optional string client_address = 2;
  if (has_client_address()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->client_address(), output);
  }

  // optional uint64 last_tick_time = 3;
  if (has_last_tick_time()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(3, this->last_tick_time(), output);
  }

  // optional uint64 create_time = 4;
  if (has_create_time()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(4, this->create_time(), output);
  }

  // optional bool parental_controls_active = 5;
  if (has_parental_controls_active()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(5, this->parental_controls_active(), output);
  }

  // optional .bgs.protocol.account.v1.GameSessionLocation location = 6;
  if (has_location()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      6, this->location(), output);
  }

  // optional bool using_igr_address = 7;
  if (has_using_igr_address()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(7, this->using_igr_address(), output);
  }

  // optional bool has_benefactor = 8;
  if (has_has_benefactor()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(8, this->has_benefactor(), output);
  }

  // optional .bgs.protocol.account.v1.IgrId igr_id = 9;
  if (has_igr_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      9, this->igr_id(), output);
  }

  // optional bool deductible = 10;
  if (has_deductible()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(10, this->deductible(), output);
  }

  // optional uint64 expire_time_ms = 11;
  if (has_expire_time_ms()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(11, this->expire_time_ms(), output);
  }

  // optional string mac_address = 12;
  if (has_mac_address()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      12, this->mac_address(), output);
  }

  // optional bool igr_paid = 13;
  if (has_igr_paid()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(13, this->igr_paid(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.session.v1.SessionState)
}
