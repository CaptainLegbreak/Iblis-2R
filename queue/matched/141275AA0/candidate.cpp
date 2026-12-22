// bgs::protocol::connection::v1::ConnectResponse::SerializeWithCachedSizes, as protoc wrote it in connection_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141275AA0
void bgs::protocol::connection::v1::ConnectResponse::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.connection.v1.ConnectResponse)
  // required .bgs.protocol.ProcessId server_id = 1;
  if (has_server_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->server_id(), output);
  }

  // optional .bgs.protocol.ProcessId client_id = 2;
  if (has_client_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->client_id(), output);
  }

  // optional uint32 bind_result = 3;
  if (has_bind_result()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(3, this->bind_result(), output);
  }

  // optional .bgs.protocol.connection.v1.BindResponse bind_response = 4;
  if (has_bind_response()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->bind_response(), output);
  }

  // optional .bgs.protocol.connection.v1.ConnectionMeteringContentHandles content_handle_array = 5;
  if (has_content_handle_array()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      5, this->content_handle_array(), output);
  }

  // optional uint64 server_time = 6;
  if (has_server_time()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(6, this->server_time(), output);
  }

  // optional bool use_bindless_rpc = 7 [default = false];
  if (has_use_bindless_rpc()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(7, this->use_bindless_rpc(), output);
  }

  // optional .bgs.protocol.connection.v1.ConnectionMeteringContentHandles binary_content_handle_array = 8;
  if (has_binary_content_handle_array()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      8, this->binary_content_handle_array(), output);
  }

  // optional string ciid = 9;
  if (has_ciid()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      9, this->ciid(), output);
  }

  // optional uint32 connected_region = 10;
  if (has_connected_region()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(10, this->connected_region(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.connection.v1.ConnectResponse)
}
