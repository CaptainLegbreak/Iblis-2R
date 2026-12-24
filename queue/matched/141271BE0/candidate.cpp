// bgs::protocol::connection::v1::ConnectRequest::mutable_bind_request, as protoc wrote it in connection_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_ConnectRequest_bind_request
#include "bgs/low/pb/client/connection_service.pb.h"
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::connection::v1::BindRequest::SharedCtor() {
  _cached_size_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::connection::v1::BindRequest::BindRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.connection.v1.BindRequest)
}

IBLIS_SHDTOR void bgs::protocol::connection::v1::BindRequest::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::connection::v1::BindRequest::~BindRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.connection.v1.BindRequest)
  SharedDtor();
}

// 0x0000000141271BE0
::bgs::protocol::connection::v1::BindRequest* bgs::protocol::connection::v1::ConnectRequest::mutable_bind_request() {
  set_has_bind_request();
  if (bind_request_ == NULL) bind_request_ = new ::bgs::protocol::connection::v1::BindRequest;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.connection.v1.ConnectRequest.bind_request)
  return bind_request_;
}
