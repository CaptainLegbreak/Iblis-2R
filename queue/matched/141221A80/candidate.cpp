// bgs::protocol::presence::v1::BatchSubscribeResponse::~BatchSubscribeResponse, as protoc wrote it in presence_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/presence_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::presence::v1::BatchSubscribeResponse::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::presence::v1::BatchSubscribeResponse::~BatchSubscribeResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.presence.v1.BatchSubscribeResponse)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::presence::v1::BatchSubscribeResponse::BatchSubscribeResponse() {}

// 0x0000000141221A80 thunk vdtor:bgs::protocol::presence::v1::BatchSubscribeResponse
