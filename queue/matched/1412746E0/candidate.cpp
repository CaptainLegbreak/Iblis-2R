// bgs::protocol::connection::v1::ConnectRequest::SerializeWithCachedSizes, as protoc wrote it in connection_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412746E0
void bgs::protocol::connection::v1::ConnectRequest::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.connection.v1.ConnectRequest)
  // optional .bgs.protocol.ProcessId client_id = 1;
  if (has_client_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->client_id(), output);
  }

  // optional .bgs.protocol.connection.v1.BindRequest bind_request = 2;
  if (has_bind_request()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->bind_request(), output);
  }

  // optional bool use_bindless_rpc = 3 [default = true];
  if (has_use_bindless_rpc()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(3, this->use_bindless_rpc(), output);
  }

  // optional .bgs.protocol.connection.v1.MeteringLevel metering_level = 4;
  if (has_metering_level()) {
    ::google::protobuf::internal::WireFormatLite::WriteEnum(
      4, this->metering_level(), output);
  }

  // optional .bgs.protocol.connection.v1.ClientSdkVersionInfo client_sdk_info = 5;
  if (has_client_sdk_info()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      5, this->client_sdk_info(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.connection.v1.ConnectRequest)
}
