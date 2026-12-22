// bgs::protocol::session::v2::client::SessionVariables::SerializeWithCachedSizes, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141281F80
void bgs::protocol::session::v2::client::SessionVariables::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.session.v2.client.SessionVariables)
  // optional uint32 creation_timeout_s = 1;
  if (has_creation_timeout_s()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(1, this->creation_timeout_s(), output);
  }

  // optional uint32 recommended_mark_alive_interval_s = 2;
  if (has_recommended_mark_alive_interval_s()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(2, this->recommended_mark_alive_interval_s(), output);
  }

  // optional uint32 max_mark_alive_interval_s = 3;
  if (has_max_mark_alive_interval_s()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(3, this->max_mark_alive_interval_s(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.session.v2.client.SessionVariables)
}
