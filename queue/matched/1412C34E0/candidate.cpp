// bgs::protocol::SignedIntRange::~SignedIntRange, as protoc wrote it in range.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/range.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::SignedIntRange::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::SignedIntRange::~SignedIntRange() {
  // @@protoc_insertion_point(destructor:bgs.protocol.SignedIntRange)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::SignedIntRange::SignedIntRange() {}

// 0x00000001412C34E0 thunk vdtor:bgs::protocol::SignedIntRange
