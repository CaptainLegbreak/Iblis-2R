// bgs::protocol::game_utilities::v2::client::ProcessTaskRequest::~ProcessTaskRequest, as protoc wrote it in game_utilities_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/game_utilities_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::game_utilities::v2::client::ProcessTaskRequest::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::game_utilities::v2::client::ProcessTaskRequest::~ProcessTaskRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.game_utilities.v2.client.ProcessTaskRequest)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::game_utilities::v2::client::ProcessTaskRequest::ProcessTaskRequest() {}

// 0x00000001411C36A0 thunk vdtor:bgs::protocol::game_utilities::v2::client::ProcessTaskRequest
