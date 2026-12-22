// bgs::protocol::session::v1::MarkSessionsAliveRequest::~MarkSessionsAliveRequest, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::session::v1::MarkSessionsAliveRequest::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::session::v1::MarkSessionsAliveRequest::~MarkSessionsAliveRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v1.MarkSessionsAliveRequest)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::session::v1::MarkSessionsAliveRequest::MarkSessionsAliveRequest() {}

// 0x00000001411BB590 thunk vdtor:bgs::protocol::session::v1::MarkSessionsAliveRequest
