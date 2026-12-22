// bgs::protocol::connection::v1::ConnectRequest::IsInitialized, as protoc wrote it in connection_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141274DA0
bool bgs::protocol::connection::v1::ConnectRequest::IsInitialized() const {

  if (has_client_id()) {
    if (!this->client_id().IsInitialized()) return false;
  }
  if (has_bind_request()) {
    if (!this->bind_request().IsInitialized()) return false;
  }
  return true;
}
