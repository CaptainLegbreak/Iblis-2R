// bgs::protocol::connection::v1::ConnectionMeteringContentHandles::~ConnectionMeteringContentHandles, as protoc wrote it in connection_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::connection::v1::ConnectionMeteringContentHandles::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::connection::v1::ConnectionMeteringContentHandles::~ConnectionMeteringContentHandles() {
  // @@protoc_insertion_point(destructor:bgs.protocol.connection.v1.ConnectionMeteringContentHandles)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::connection::v1::ConnectionMeteringContentHandles::ConnectionMeteringContentHandles() {}

// 0x0000000141274E40 thunk vdtor:bgs::protocol::connection::v1::ConnectionMeteringContentHandles
