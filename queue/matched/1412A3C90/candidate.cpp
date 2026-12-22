// bgs::protocol::session::v1::IgrId::~IgrId, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::session::v1::IgrId::SharedDtor() {
  if (has_type()) {
    clear_type();
  }
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::session::v1::IgrId::~IgrId() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v1.IgrId)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::session::v1::IgrId::IgrId() {}

// 0x00000001412A3C90 thunk vdtor:bgs::protocol::session::v1::IgrId
