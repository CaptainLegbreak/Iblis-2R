// bgs::protocol::connection::v1::ConnectResponse::mutable_client_id, as protoc wrote it in connection_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_ConnectResponse_client_id
#include "bgs/low/pb/client/connection_service.pb.h"
#include "bgs/low/pb/client/rpc_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::ProcessId::SharedCtor() {
  _cached_size_ = 0;
  label_ = 0u;
  epoch_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::ProcessId::ProcessId()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.ProcessId)
}

IBLIS_SHDTOR void bgs::protocol::ProcessId::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::ProcessId::~ProcessId() {
  // @@protoc_insertion_point(destructor:bgs.protocol.ProcessId)
  SharedDtor();
}

// 0x00000001411ED2F0
::bgs::protocol::ProcessId* bgs::protocol::connection::v1::ConnectResponse::mutable_client_id() {
  set_has_client_id();
  if (client_id_ == NULL) client_id_ = new ::bgs::protocol::ProcessId;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.connection.v1.ConnectResponse.client_id)
  return client_id_;
}
