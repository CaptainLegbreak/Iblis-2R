// bgs::protocol::authentication::v2::client::GenerateAuthTokenRequest::~GenerateAuthTokenRequest, as protoc wrote it in authentication_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/authentication_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::authentication::v2::client::GenerateAuthTokenRequest::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::authentication::v2::client::GenerateAuthTokenRequest::~GenerateAuthTokenRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.authentication.v2.client.GenerateAuthTokenRequest)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::authentication::v2::client::GenerateAuthTokenRequest::GenerateAuthTokenRequest() {}

// 0x0000000141287950 thunk vdtor:bgs::protocol::authentication::v2::client::GenerateAuthTokenRequest
