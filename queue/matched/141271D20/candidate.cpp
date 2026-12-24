// bgs::protocol::connection::v1::ConnectResponse::mutable_bind_response, as protoc wrote it in connection_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_ConnectResponse_bind_response
#include "bgs/low/pb/client/connection_service.pb.h"
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::connection::v1::BindResponse::SharedCtor() {
  _cached_size_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::connection::v1::BindResponse::BindResponse()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.connection.v1.BindResponse)
}

IBLIS_SHDTOR void bgs::protocol::connection::v1::BindResponse::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::connection::v1::BindResponse::~BindResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.connection.v1.BindResponse)
  SharedDtor();
}

// 0x0000000141271D20
::bgs::protocol::connection::v1::BindResponse* bgs::protocol::connection::v1::ConnectResponse::mutable_bind_response() {
  set_has_bind_response();
  if (bind_response_ == NULL) bind_response_ = new ::bgs::protocol::connection::v1::BindResponse;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.connection.v1.ConnectResponse.bind_response)
  return bind_response_;
}
