// bgs::protocol::authentication::v2::client::LogonQueueState::~LogonQueueState, as protoc wrote it in authentication_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/authentication_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::authentication::v2::client::LogonQueueState::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::authentication::v2::client::LogonQueueState::~LogonQueueState() {
  // @@protoc_insertion_point(destructor:bgs.protocol.authentication.v2.client.LogonQueueState)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::authentication::v2::client::LogonQueueState::LogonQueueState() {}

// 0x000000014128A980 thunk vdtor:bgs::protocol::authentication::v2::client::LogonQueueState
