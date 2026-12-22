// bgs::protocol::resources::v1::ContentHandleRequest::~ContentHandleRequest, as protoc wrote it in resource_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/resource_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::resources::v1::ContentHandleRequest::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::resources::v1::ContentHandleRequest::~ContentHandleRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.resources.v1.ContentHandleRequest)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::resources::v1::ContentHandleRequest::ContentHandleRequest() {}

// 0x0000000141223DC0 thunk vdtor:bgs::protocol::resources::v1::ContentHandleRequest
