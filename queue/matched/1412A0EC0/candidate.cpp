// bgs::protocol::session::v1::SessionState::~SessionState, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::session::v1::SessionState::SharedDtor() {
  if (client_address_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete client_address_;
  }
  if (mac_address_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete mac_address_;
  }
  if (this != default_instance_) {
    delete handle_;
    delete location_;
    delete igr_id_;
  }
}

IBLIS_DTOR bgs::protocol::session::v1::SessionState::~SessionState() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v1.SessionState)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::session::v1::SessionState::SessionState() {}

// 0x00000001412A0EC0 thunk vdtor:bgs::protocol::session::v1::SessionState
