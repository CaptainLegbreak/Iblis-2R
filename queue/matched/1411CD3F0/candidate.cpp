// bgs::protocol::authentication::v1::LogonQueueUpdateRequest::~LogonQueueUpdateRequest, as protoc wrote it in authentication_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/authentication_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::authentication::v1::LogonQueueUpdateRequest::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::authentication::v1::LogonQueueUpdateRequest::~LogonQueueUpdateRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.authentication.v1.LogonQueueUpdateRequest)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::authentication::v1::LogonQueueUpdateRequest::LogonQueueUpdateRequest() {}

// 0x00000001411CD3F0 thunk vdtor:bgs::protocol::authentication::v1::LogonQueueUpdateRequest
