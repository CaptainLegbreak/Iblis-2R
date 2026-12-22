// bgs::protocol::connection::v1::EchoRequest::IsInitialized, as protoc wrote it in connection_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141278670
bool bgs::protocol::connection::v1::EchoRequest::IsInitialized() const {

  if (has_forward()) {
    if (!this->forward().IsInitialized()) return false;
  }
  return true;
}
